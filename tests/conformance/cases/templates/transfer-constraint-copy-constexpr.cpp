/* cf-test
purpose = "Check a copy constructor requirement using a previously declared static constexpr function."
clauses = ["class.copy.ctor", "special", "temp.constr.order"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T>
concept One = sizeof(T) > 0;
template<class T>
concept Wide = One<T> && (sizeof(T) > 4);
template<class T> struct X {
  int n;
  X() = default;
  static constexpr bool wide() { return sizeof(T) > 4; }
  X(const X &)
    requires(wide())
  {
    n = 1;
  }
  X(const X &) { n = 42; }
};
int main() {
  using Y = X<int>;
  Y a;
  a.n = 42;
  Y b(a);
  return b.n;
}
