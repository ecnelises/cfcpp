/* cf-test
purpose = "Completing a class alone need not instantiate the exception specification of its copy assignment operator."
clauses = ["class.copy.assign", "special", "except.spec"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X &operator=(const X &) noexcept(T::missing) {
    n = 42;
    return *this;
  }
};
using Y = X<int>;
int main() { return sizeof(Y) ? 42 : 1; }
