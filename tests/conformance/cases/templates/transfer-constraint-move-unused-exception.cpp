/* cf-test
purpose = "Completing a class alone need not instantiate the exception specification of its move constructor."
clauses = ["class.copy.ctor", "special", "except.spec"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X(X &&) noexcept(T::missing) { n = 42; }
};
using Y = X<int>;
int main() { return sizeof(Y) ? 42 : 1; }
