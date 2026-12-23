/* cf-test
purpose = "Order user and implicit list guide templates."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T> i, int = 0) : n(42) {}
};
template <class T> X(std::initializer_list<T>, short s = 1) -> X<T>;
int main() {
  X x{1, 2, 3};
  return x.n;
}
