Getting started
===============

Installation
------------

You can install the latest release of `cspy` from PyPi_ by:

.. code-block:: none

    pip install cspy

.. _PyPi: https://pypi.python.org/pypi/cspy

Alternatively, you can clone the latest development version of `cspy` from the repository_:

.. code-block:: none

    git clone https://github.com/torressa/cspy


.. _repository: https://github.com/torressa/cspy

Requirements
************
The requirements for running `cspy` are:

 - NetworkX_: Graph manipulation and creation.
 - NumPY_: Array manipulation.


.. _NetworkX: https://networkx.github.io/documentation/stable/
.. _NumPy: https://docs.scipy.org/doc/numpy/reference/


C++ library
***********
Using `cspy` from a C++ CMake project (``FetchContent`` downloads and builds `cspy`, LEMON and spdlog for you):

``CMakeLists.txt``:

.. code-block:: cmake

    cmake_minimum_required(VERSION 3.14)
    project(example CXX)

    include(FetchContent)
    FetchContent_Declare(
      cspy
      GIT_REPOSITORY "https://github.com/torressa/cspy"
      GIT_TAG "master")
    FetchContent_MakeAvailable(cspy)

    add_executable(example main.cc)
    target_link_libraries(example PRIVATE cspy::BiDirectionalCpp)

``main.cc``:

.. code-block:: cpp

    #include <iostream>

    #include "src/cc/bidirectional.h"

    int main() {
      bidirectional::BiDirectional bidirectional(
          5, 5, 0, 4, {4.0, 20.0}, {1.0, 0.0});
      bidirectional.addNodes({0, 1, 2, 3, 4});
      bidirectional.addEdge(0, 1, 0.0, {1, 2});
      bidirectional.addEdge(1, 2, 0.0, {1, 0.3});
      bidirectional.addEdge(2, 3, -10.0, {1, 3});
      bidirectional.addEdge(2, 4, 10.0, {1, 2});
      bidirectional.addEdge(3, 4, 0.0, {1, 10});
      bidirectional.run();
      std::cout << "cost = " << bidirectional.getTotalCost() << std::endl;
    }
