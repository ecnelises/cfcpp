/* cf-test
purpose = "An implicit transfer uses the weaker viable copy constructor of its base."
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
  X(const X &)
    requires Wide<T>
  {
    n = 1;
  }
  X(const X &)
    requires One<T>
  {
    n = 42;
  }
};
struct Sub : X<int> {};
int main() {
  using Y = Sub;
  Y a;
  a.n = 42;
  Y b(a);
  return b.n;
}
