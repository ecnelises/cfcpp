/* cf-test
purpose = "Selecting the copy constructor instantiates its invalid exception specification."
clauses = ["class.copy.ctor", "special", "except.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X(const X &) noexcept(T::missing) { n = 42; } // cf-fail
};
using Y = X<int>;
int main() {
  Y a;
  a.n = 42;
  Y b(a);
  return b.n;
}
