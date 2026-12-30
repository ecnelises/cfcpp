/* cf-test
purpose = "Consider access in the class whose implicit constructor initializes a private member object."
clauses = ["class.default.ctor", "class.friend"]
mode = "run"
result = 42
*/
#include <type_traits>
class B {
  friend struct D;
  template<class T = int> B() noexcept {}

public:
  B(int) {}
};
struct D {
  B b;
};
static_assert(std::is_nothrow_default_constructible_v<D>);
int main() {
  D d;
  return 42;
}
