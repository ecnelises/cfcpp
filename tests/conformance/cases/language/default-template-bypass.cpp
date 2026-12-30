/* cf-test
purpose = "An explicit member initializer bypasses a deleted constructor template."
clauses = ["class.default.ctor", "class.base.init"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  template<class T = int> B() = delete;
  B(int) {}
};
struct C {
  B b{1};
};
static_assert(std::is_default_constructible_v<C>);
int main() {
  C c;
  return 42;
}
