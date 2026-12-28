/* cf-test
purpose = "Selecting the copy assignment operator instantiates its invalid exception specification."
clauses = ["class.copy.assign", "special", "except.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X &operator=(const X &) noexcept(T::missing) { // cf-fail
    n = 42;
    return *this;
  }
};
using Y = X<int>;
int main() {
  Y a;
  a.n = 42;
  Y b;
  b = a;
  return b.n;
}
