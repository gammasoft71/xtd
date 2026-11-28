cmake_minimum_required(VERSION 3.20)

# Project
project(xtd.tunit.main)
include("../../scripts/cmake/xtd_commands.cmake")
include("../../scripts/cmake/xtd_version.cmake")
add_include_directories("include")
add_references(xtd.tunit)
add_sources(
  "include/xtd/tunit/main/main.hpp"
  "include/xtd/tunit/main/main"
  "include/xtd/xtd.tunit.main"
  "include/xtd/xtd.tunit.main.hpp"
)
add_sources(
  "src/xtd/tunit/main/main.cpp"
)
target_type(${XTD_LIBRARY_TYPE})

# Install
add_install_include_directories("include/xtd")
install_component()
