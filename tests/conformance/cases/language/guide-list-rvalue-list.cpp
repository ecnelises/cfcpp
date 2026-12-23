/* cf-test
purpose = "Bind the braced list to an rvalue reference."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T> &&x, int v = 14) : n(v * x.size()) {}
};
int main() {
  X x{1, 2, 3};
  return x.n;
}
