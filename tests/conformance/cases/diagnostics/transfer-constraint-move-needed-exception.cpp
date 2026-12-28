/* cf-test
purpose = "Using the enclosing operation requires a valid exception specification on the selected move constructor of its field."
clauses = ["class.copy.ctor", "special", "except.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X(X &&) noexcept(T::missing) { n = 42; } // cf-fail
};
struct Y {
  X<int> x;
};
int main() {
  Y a;
  a.x.n = 42;
  Y b(static_cast<Y &&>(a));
  return b.x.n;
}
