/* cf-test
purpose = "Using the enclosing operation requires a valid exception specification on the selected move assignment operator of its field."
clauses = ["class.copy.assign", "special", "except.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X &operator=(X &&) noexcept(T::missing) { // cf-fail
    n = 42;
    return *this;
  }
};
struct Y {
  X<int> x;
};
int main() {
  Y a;
  a.x.n = 42;
  Y b;
  b = static_cast<Y &&>(a);
  return b.x.n;
}
