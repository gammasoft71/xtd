#include <xtd/xtd>

namespace xtd::manual_tests {
  class program {
  public:
    static auto main() {
      console::write_line("Hello, World!");
    }
  };
}

auto main() -> int {
  return startup::run(manual_tests::program::main);
}

// This code produces the following output :
//
// Hello, World!
