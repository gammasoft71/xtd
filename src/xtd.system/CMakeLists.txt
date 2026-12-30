cmake_minimum_required(VERSION 3.20)

# Project
project(xtd.system)
include("../../scripts/cmake/xtd_commands.cmake")
include("../../scripts/cmake/xtd_version.cmake")
add_include_directories("include")

add_references(xtd.core)
add_sources(
  "include/xtd/xtd.system"
  "include/xtd/xtd.system.hpp"
  "include/xtd/xtd.system"
)
add_sources(
  "src/xtd/foo.cpp"
)
target_type(${XTD_LIBRARY_TYPE})

# Install
add_install_include_directories("include/xtd")
install_component()
