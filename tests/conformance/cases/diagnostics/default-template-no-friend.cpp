/* cf-test
purpose = "A class with no grant of friendship cannot use a private constructor template for a member."
clauses = ["class.default.ctor", "class.friend"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
#include <type_traits>
class B {
  template<class T = int> B() noexcept {}

public:
  B(int) {}
};
struct D {
  B b;
};
static_assert(!std::is_default_constructible_v<D>);
int main() {
  D d; // cf-fail
  return 42;
}
