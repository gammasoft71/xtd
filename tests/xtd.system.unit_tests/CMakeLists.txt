cmake_minimum_required(VERSION 3.20)

# Project
project(xtd.system.unit_tests)
include("../../scripts/cmake/xtd_commands.cmake")
include("../../scripts/cmake/xtd_version.cmake")
add_sources(
  "src/xtd/threading/tests/timer_tests.cpp"
)
add_references(xtd.tunit.main)
target_default_namespace("xtd::tests")
target_type(TEST_APPLICATION)
