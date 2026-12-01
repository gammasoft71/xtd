#include <xtd/xtd>

namespace xtd::forms::manual_tests {
  class form1 : public form {
  public:
    form1() {
      text("form1");
      client_size({800, 450});
    }
  };
  
  class program {
  public:
    static auto main() {
      application::run(form1 {});
    }
  };
}

auto main() -> int {
  return startup::run(manual_tests::program::main);
}
