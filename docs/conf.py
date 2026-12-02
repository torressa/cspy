# Configuration file for the Sphinx documentation builder.
#
# This file only contains a selection of the most common options. For a full
# list see the documentation:
# http://www.sphinx-doc.org/en/master/config

# -- Path setup --------------------------------------------------------------

# If extensions (or modules to document with autodoc) are in another directory,
# add these directories to sys.path here. If the directory is relative to the
# documentation root, use os.path.abspath to make it absolute, like shown here.
#
import os
import sys
import subprocess

# The `cspy` package is assembled by CMake from ``src/python`` and its compiled
# SWIG wrapper is not needed to render docstrings. Register the source tree as
# ``cspy`` and mock the wrapper, so the docs always match the checked out code.
import importlib.util

_src = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "src", "python"))
_spec = importlib.util.spec_from_file_location(
    "cspy",
    os.path.join(_src, "__init__.py"),
    submodule_search_locations=[_src],
)
_cspy = importlib.util.module_from_spec(_spec)
sys.modules["cspy"] = _cspy
from unittest import mock

sys.modules["cspy.algorithms.pyBiDirectionalCpp"] = mock.MagicMock()
_spec.loader.exec_module(_cspy)

# -- Project information -----------------------------------------------------
project = "cspy"
copyright = "2026, David Torres Sanchez"
author = "David Torres Sanchez"

# The full version, including alpha/beta/rc tags
release = "1.1.0"

# -- General configuration ---------------------------------------------------

# Add any Sphinx extension module names here, as strings. They can be
# extensions coming with Sphinx (named 'sphinx.ext.*') or your custom
# ones.
extensions = [
    "sphinx.ext.autodoc",
    "sphinx.ext.mathjax",
    "sphinx.ext.imgmath",
    "breathe",
]
breathe_default_project = "cspy"
pngmath_use_preview = True
master_doc = "index"
# Add any paths that contain templates here, relative to this directory.
templates_path = ["_templates"]

# List of patterns, relative to source directory, that match files and
# directories to ignore when looking for source files.
# This pattern also affects html_static_path and html_extra_path.
exclude_patterns = ["_build", "Thumbs.db", ".DS_Store"]

# -- Options for HTML output -------------------------------------------------

# The theme to use for HTML and HTML Help pages.  See the documentation for
# a list of builtin themes.
#
# html_theme = 'classic'
html_theme = "furo"

# Add any paths that contain custom static files (such as style sheets) here,
# relative to this directory. They are copied after the builtin static files,
# so a file named "default.css" will overwrite the builtin "default.css".
html_static_path = ["_static"]

breathe_projects = {}
subprocess.call("doxygen", shell=True)
breathe_projects["cspy"] = "xml"
