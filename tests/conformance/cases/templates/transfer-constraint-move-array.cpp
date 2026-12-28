/* cf-test
purpose = "An implicit transfer uses the weaker viable move constructor of an array element."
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
  X(X &&)
    requires Wide<T>
  {
    n = 1;
  }
  X(X &&)
    requires One<T>
  {
    n = 42;
  }
};
struct Field {
  X<int> object[1];
};
int main() {
  using Y = Field;
  Y a;
  a.object[0].n = 42;
  Y b(static_cast<Y &&>(a));
  return b.object[0].n;
}
