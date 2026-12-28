/* cf-test
purpose = "An implicit transfer uses the weaker viable copy assignment operator of an array element."
clauses = ["class.copy.assign", "special", "temp.constr.order"]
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
  X &operator=(const X &)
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
struct Field {
  X<int> object[1];
};
int main() {
  using Y = Field;
  Y a;
  a.object[0].n = 42;
  Y b;
  b = a;
  return b.object[0].n;
}
