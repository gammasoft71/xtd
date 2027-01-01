#include <xtd/threading/timer>
#include <xtd/tunit/assert>
#include <xtd/tunit/string_assert>
#include <xtd/tunit/test_class_attribute>

using namespace xtd::threading;
using namespace xtd::tunit;

namespace xtd::threading::tests {
  class test_class_(timer_tests) {
    auto test_method_(default_constructor) {
      auto t1 = timer {};
      assert::are_equal("xtd::threading::timer", t1.to_string());
    }
  };
}
