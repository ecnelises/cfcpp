/* cf-test
purpose = "Retry an ordinary constructor if a temporary list cannot bind."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T> &, int = 0) : n(1) {}
  X(T, T) : n(42) {}
};
int main() {
  X x{20, 22};
  return x.n;
}
