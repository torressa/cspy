#include "labelling.h"

#include <algorithm> // sort, includes, copy_if, push/make_heap
#include <iostream>  // ostream
#include <utility>   // move

namespace labelling {

/**
 * Label
 */

/* Constructors */

Label::Label(
    const double&                weight_in,
    const bidirectional::Vertex& vertex_in,
    std::vector<double>          resource_consumption_in,
    std::vector<int>             partial_path_in,
    bidirectional::Params*       params_ptr_in)
    : weight(weight_in),
      vertex(vertex_in),
      resource_consumption(std::move(resource_consumption_in)),
      partial_path(std::move(partial_path_in)),
      params_ptr(params_ptr_in) {
  if (params_ptr->elementary) {
    // Insert elements of partial_path
    unreachable_nodes.insert(partial_path.cbegin(), partial_path.cend());
  }
};

Label::Label(
    const double&                weight_in,
    const bidirectional::Vertex& vertex_in,
    std::vector<double>          resource_consumption_in,
    std::vector<int>             partial_path_in,
    bidirectional::Params*       params_ptr_in,
    const double&                phi_in)
    : Label(
          weight_in,
          vertex_in,
          std::move(resource_consumption_in),
          std::move(partial_path_in),
          params_ptr_in) {
  setPhi(phi_in);
}

/* Public methods */

Label Label::extend(
    const bidirectional::AdjVertex&  adjacent_vertex,
    const bidirectional::Directions& direction,
    const std::vector<double>&       max_res,
    const std::vector<double>&       min_res) {
  // extract partial_path
  auto new_partial_path = partial_path;
  // extract vertex
  const bidirectional::Vertex& new_node = adjacent_vertex.vertex;
  // update partial_path
  new_partial_path.push_back(new_node.user_id);
  // Propagate resources
  std::vector<double> new_resources;
  if (direction == bidirectional::FWD) {
    if (params_ptr->ref_callback == nullptr) {
      new_resources = bidirectional::additiveForwardREF(
          resource_consumption, adjacent_vertex.resource_consumption);
    } else {
      new_resources = params_ptr->ref_callback->REF_fwd(
          resource_consumption,
          vertex.user_id,
          new_node.user_id,
          adjacent_vertex.resource_consumption,
          partial_path,
          weight);
    }
  } else {
    // backward
    if (params_ptr->ref_callback == nullptr) {
      new_resources = bidirectional::additiveBackwardREF(
          resource_consumption,
          adjacent_vertex.resource_consumption,
          params_ptr->critical_res);
    } else {
      new_resources = params_ptr->ref_callback->REF_bwd(
          resource_consumption,
          new_node.user_id,
          vertex.user_id,
          adjacent_vertex.resource_consumption,
          partial_path,
          weight);
    }
  }
  // Create new label
  Label new_label(
      weight + adjacent_vertex.weight,
      new_node,
      std::move(new_resources),
      std::move(new_partial_path),
      params_ptr);
  // Check feasibility (soft=true) before returning label
  if (new_label.checkFeasibility(max_res, min_res, true)) {
    return new_label;
  } else {
    // Update current labels unreachable_nodes
    if (params_ptr->elementary) {
      // Push new node (direction doesn't matter here as edges have been
      // reversed for backward extensions)
      unreachable_nodes.insert(new_node.user_id);
    }
  }
  return Label();
}

bool Label::checkFeasibility(
    const std::vector<double>& max_res,
    const std::vector<double>& min_res,
    const bool&                soft) const {
  const int& resource_size = resource_consumption.size();
  const int& c_res         = params_ptr->critical_res;
  for (int i = 0; i < resource_size; i++) {
    // Always check maximum resources
    if (resource_consumption[i] <= max_res[i]) {
      // Check against minimum resources only if:
      // 1. `i` is the index of the critical resource (as the value will carry
      // the halfway point and should always be checked).
      // 2. The check is not soft.
      // 3. The check is soft and value is <= 0 (in case we have negative
      // minimum resources).
      if (i == c_res || !soft || (soft && min_res[i] <= 0))
        if (resource_consumption[i] >= min_res[i]) {
          ;
        } else {
          // The label is infeasible because of violating a minimum resource
          // bound
          return false;
        }
    } else {
      // The label is infeasible because of violating a maximum resource bound
      return false;
    }
  }
  // The label is feasible
  return true;
}

bool Label::checkThreshold(const double& threshold) const {
  if (weight <= threshold)
    return true;
  return false;
}

bool Label::checkStPath(const int& source_id, const int& sink_id) const {
  if ((partial_path[0] == source_id && partial_path.back() == sink_id) ||
      (partial_path.back() == source_id && partial_path[0] == sink_id))
    return true;
  return false;
}

bool Label::checkPathExtension(const int& user_id) const {
  if (partial_path.back() == user_id) {
    return false;
  };

  if (params_ptr->two_cycle_elimination && partial_path.size() > 1 &&
      getPredecessorId() == user_id) {
    return false;
  }

  return true;
}

bool Label::checkSameFeasibleExtensionTwoCycleSimple(const Label& other) const {
  return other.partial_path.size() > 1 && partial_path.size() > 1 &&
         other.getPredecessorId() == getPredecessorId();
}

bool Label::checkSameFeasibleExtensionElementary(const Label& other) const {
  if (unreachable_nodes.size() == 0)
    return false;

  if (other.unreachable_nodes.size() == 0)
    return false;

  if (!std::includes(
          other.unreachable_nodes.begin(),
          other.unreachable_nodes.end(),
          unreachable_nodes.begin(),
          unreachable_nodes.end())) {
    return false;
  }

  return true;
}

bool Label::checkSameFeasibleExtension(const Label& other) const {
  if (params_ptr->elementary) {
    return checkSameFeasibleExtensionElementary(other);
  }

  if (params_ptr->two_cycle_elimination) {
    return checkSameFeasibleExtensionTwoCycleSimple(other);
  }

  // always same extension if RCSPP without cycle-elimination
  return true;
}

bool Label::checkDominance(
    const Label&                     other,
    const bidirectional::Directions& direction) const {
  const int&                 resource_size = resource_consumption.size();
  const int&                 c_res         = params_ptr->critical_res;
  const std::vector<double>& max_res       = params_ptr->max_res;
  const std::vector<double>& min_res       = params_ptr->min_res;
  const bool                 bounded = !min_res.empty() && !max_res.empty();

  if (weight == other.weight) {
    // Check if all resources are equal
    bool all_res_equal = std::equal(
        resource_consumption.cbegin(),
        resource_consumption.cend(),
        other.resource_consumption.cbegin(),
        other.resource_consumption.cend());
    if (all_res_equal) {
      return false;
    }
  }
  // Compare weight
  if (weight > other.weight) {
    return false;
  }
  if (direction == bidirectional::FWD) {
    // Forward
    for (int i = 0; i < resource_size; i++) {
      if (resource_consumption[i] > other.resource_consumption[i]) {
        return false;
      }
      if (bounded && resource_consumption[i] < min_res[i] &&
          resource_consumption[i] != other.resource_consumption[i]) {
        return false;
      }
    }
  } else {
    // Backward
    // Compare critical resource
    if (resource_consumption[c_res] < other.resource_consumption[c_res]) {
      return false;
    }
    if (bounded &&
        max_res[c_res] - resource_consumption[c_res] < min_res[c_res] &&
        resource_consumption[c_res] != other.resource_consumption[c_res]) {
      return false;
    }
    // Compare the rest
    for (int i = 0; i < resource_size; i++) {
      // Exclude critical_res
      if (i != c_res) {
        if (resource_consumption[i] > other.resource_consumption[i]) {
          return false;
        }
        if (bounded && resource_consumption[i] < min_res[i] &&
            resource_consumption[i] != other.resource_consumption[i]) {
          return false;
        }
      }
    }
  }

  if (!checkSameFeasibleExtension(other)) {
    return false;
  }

  // this dominates other
  return true;
}

bool Label::fullDominance(
    const Label&                     other,
    const bidirectional::Directions& direction) const {
  const bool& this_dominates  = checkDominance(other, direction);
  const bool& other_dominates = other.checkDominance(*this, direction);

  if (this_dominates)
    return true;

  bool result = false;
  if (!this_dominates && !other_dominates) {
    bidirectional::Directions flipped_direction;
    if (direction == bidirectional::FWD)
      flipped_direction = bidirectional::BWD;
    else
      flipped_direction = bidirectional::FWD;
    const bool& this_dominates_flipped =
        checkDominance(other, flipped_direction);
    if (this_dominates_flipped || weight < other.weight)
      result = true;
  }
  return result;
}

std::string Label::getString() const {
  std::string s = "";
  if (partial_path.size() > 0) {
    s += "Label(node=" + std::to_string(vertex.user_id);
    s += ", weight= " + std::to_string(weight) + ", res[";
    for (const auto& r : resource_consumption)
      s += std::to_string(r) + ",";
    s += "], partial_path=[";
    for (const auto& n : partial_path)
      s += std::to_string(n) + ",";
    s += "])";
  }
  return s;
}

/* Operator Overloads */

bool operator==(const Label& label1, const Label& label2) {
  if (label1.vertex.lemon_id != label2.vertex.lemon_id)
    return false;
  if (label1.weight != label2.weight)
    return false;
  if (label1.partial_path != label2.partial_path)
    return false;
  /// Check every resource for inequality
  for (int i = 0; i < label1.resource_consumption.size(); i++) {
    if (label1.resource_consumption[i] != label2.resource_consumption[i]) {
      return false;
    }
  }
  return true;
}

bool operator<(const Label& label1, const Label& label2) {
  const int& c_res = label1.params_ptr->critical_res;
  return (
      label1.resource_consumption[c_res] < label2.resource_consumption[c_res]);
}

bool operator>(const Label& label1, const Label& label2) {
  const int& c_res = label1.params_ptr->critical_res;
  return (
      label1.resource_consumption[c_res] > label2.resource_consumption[c_res]);
}

std::ostream& operator<<(std::ostream& os, const Label& label) {
  return os << label.getString();
}

/**
 * Misc functionality
 */

bool runDominanceEff(
    std::vector<Label>*              efficient_labels_ptr,
    const Label&                     label,
    const bidirectional::Directions& direction,
    const bool&                      elementary) {
  bool dominated = false;
  for (auto it = efficient_labels_ptr->begin();
       it != efficient_labels_ptr->end();) {
    bool         deleted = false;
    const Label& label2  = *it;
    // Note: identical labels never dominate each other (see checkDominance)
    // check if label dominates label2
    if (label.checkDominance(label2, direction)) {
      // Delete label2
      SPDLOG_DEBUG(
          "[runDominanceEff]: Label {} is dominated by candidate.",
          label2.getString());
      it      = efficient_labels_ptr->erase(it);
      deleted = true;
    } else if (label2.checkDominance(label, direction)) {
      dominated = true;
      break;
    }

    if (!deleted)
      ++it;
  }
  return dominated;
}

Label getNextLabel(
    std::vector<Label>*              labels_ptr,
    const bidirectional::Directions& direction) {
  if (direction == bidirectional::FWD)
    std::pop_heap(labels_ptr->begin(), labels_ptr->end(), std::greater<>{});
  else
    std::pop_heap(labels_ptr->begin(), labels_ptr->end());

  // Get next label as the back of the heap
  Label next_label = std::move(labels_ptr->back());
  labels_ptr->pop_back();
  return next_label;
}

Label processBwdLabel(
    const labelling::Label&    label,
    const std::vector<double>& max_res,
    const std::vector<double>& cumulative_resource,
    const bool&                invert_min_res) {
  // Invert path
  std::vector<int> new_path = label.partial_path;
  std::reverse(new_path.begin(), new_path.end());
  // Init resources
  std::vector<double> new_resources(label.resource_consumption);
  // Invert monotone resource
  const int& c_res     = label.params_ptr->critical_res;
  new_resources[c_res] = max_res[c_res] - new_resources[c_res];

  if (!invert_min_res) {
    // Elementwise cumulative_resource + new_resources
    std::transform(
        new_resources.begin(),
        new_resources.end(),
        cumulative_resource.begin(),
        new_resources.begin(),
        std::plus<double>());
  }
  return Label(
      label.weight,
      label.vertex,
      std::move(new_resources),
      std::move(new_path),
      label.params_ptr);
}

bool checkGlobalFeasibility(
    const Label&                     label,
    const bidirectional::Directions& direction,
    const std::vector<double>&       max_res,
    const std::vector<double>&       min_res) {
  if (direction == bidirectional::FWD) {
    return label.checkFeasibility(max_res, min_res);
  }
  return processBwdLabel(label, max_res, min_res, true)
      .checkFeasibility(max_res, min_res);
}

double getPhiValue(
    const labelling::Label&    fwd_label,
    const labelling::Label&    bwd_label,
    const std::vector<double>& max_res) {
  const int& id = fwd_label.params_ptr->critical_res;
  return std::abs(
      fwd_label.resource_consumption[id] -
      (max_res[id] - bwd_label.resource_consumption[id]));
}

bool halfwayCheck(const Label& label, const std::vector<Label>& labels) {
  // attempt to find path in already seen labels with lower phi value
  auto it =
      std::find_if(labels.begin(), labels.end(), [&label](const Label& l) {
        // If path already seen
        if (std::equal(
                l.partial_path.begin(),
                l.partial_path.end(),
                label.partial_path.begin(),
                label.partial_path.end())) {
          // Match if phi value is lower
          return (l.phi < label.phi);
        }
        return false;
      });
  // Path already been found with lower phi value
  if (it != labels.end())
    return false;
  // Path not been found or phi value is lower
  return true;
}

bool mergePreCheck(
    const labelling::Label&    fwd_label,
    const labelling::Label&    bwd_label,
    const std::vector<double>& max_res) {
  if (fwd_label.vertex.lemon_id == -1 || bwd_label.vertex.lemon_id == -1)
    return false;

  if (fwd_label.params_ptr->elementary) {
    // Merge paths
    std::vector<int> path = fwd_label.partial_path;
    path.insert(
        path.end(),
        bwd_label.partial_path.rbegin(),
        bwd_label.partial_path.rend());
    std::sort(path.begin(), path.end());
    const bool& contains_duplicates =
        std::adjacent_find(path.begin(), path.end()) != path.end();
    return !contains_duplicates;
  }

  // Check for 2-cycles.
  // Check at end of partial path should be sufficient since individual paths
  // are 2-cycle free
  if (fwd_label.params_ptr->two_cycle_elimination &&
      fwd_label.partial_path.size() > 1 && bwd_label.partial_path.size() > 1) {
    if (fwd_label.getPredecessorId() == bwd_label.partial_path.back())
      return false;
    if (bwd_label.getPredecessorId() == fwd_label.partial_path.back())
      return false;
  }

  return true;
}

Label mergeLabels(
    const Label&                    fwd_label,
    const Label&                    bwd_label,
    const bidirectional::AdjVertex& adj_vertex,
    const bidirectional::Vertex&    sink,
    const std::vector<double>&      max_res,
    const std::vector<double>&      min_res) {
  // No edge between the labels return empty label
  if (!adj_vertex.init) {
    return Label();
  }
  std::vector<double>    final_res;
  bidirectional::Params* params_ptr = fwd_label.params_ptr;
  // Dummy label
  auto bwd_label_ptr = std::make_unique<Label>();
  // Extend resources along edge
  if (params_ptr->ref_callback == nullptr) {
    const std::vector<double>& temp_res = bidirectional::additiveForwardREF(
        fwd_label.resource_consumption, adj_vertex.resource_consumption);
    // Process backward label (invert path and resources)
    auto bwd_label_ =
        std::make_unique<Label>(processBwdLabel(bwd_label, max_res, temp_res));
    final_res = bwd_label_->resource_consumption;
    bwd_label_ptr.swap(bwd_label_);
  } else {
    final_res = params_ptr->ref_callback->REF_join(
        fwd_label.resource_consumption,
        bwd_label.resource_consumption,
        fwd_label.vertex.user_id,
        bwd_label.vertex.user_id,
        adj_vertex.resource_consumption);
    // Invert backward resource
    const int&   c_res = params_ptr->critical_res;
    const double bwd_res_inverted =
        max_res[c_res] - bwd_label.resource_consumption[c_res];
    // in the case when default REF_join has been called (or user hasn't
    // added resource consumption)
    const double& bwd_monotone_edge =
        (adj_vertex.resource_consumption[c_res] == 0)
            ? 1
            : adj_vertex.resource_consumption[c_res];
    if (final_res[c_res] != (fwd_label.resource_consumption[c_res] +
                             bwd_monotone_edge + bwd_res_inverted)) {
      final_res[c_res] += bwd_res_inverted;
    }
    auto bwd_label_ =
        std::make_unique<Label>(processBwdLabel(bwd_label, max_res, min_res));
    bwd_label_ptr.swap(bwd_label_);
  }
  // process final weight
  const double& weight =
      fwd_label.weight + adj_vertex.weight + bwd_label_ptr->weight;

  // Merge paths
  std::vector<int> final_path = fwd_label.partial_path;
  final_path.insert(
      final_path.end(),
      bwd_label_ptr->partial_path.begin(),
      bwd_label_ptr->partial_path.end());
  // Get phi value
  const double& phi = getPhiValue(fwd_label, bwd_label, max_res);
  return Label(
      weight,
      sink,
      std::move(final_res),
      std::move(final_path),
      params_ptr,
      phi);
}

} // namespace labelling
