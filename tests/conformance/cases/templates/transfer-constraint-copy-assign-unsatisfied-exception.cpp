/* cf-test
purpose = "An unsatisfied copy assignment operator does not instantiate an invalid exception specification."
clauses = ["class.copy.assign", "special", "except.spec", "temp.constr.order"]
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
  X &operator=(const X &) noexcept(T::missing)
    requires Wide<T>
  {
    n = 1;
    return *this;
  }
  X &operator=(const X &)
    requires One<T>
  {
    n = 42;
    return *this;
  }
};
int main() {
  using Y = X<int>;
  Y a;
  a.n = 42;
  Y b;
  b = a;
  return b.n;
}
