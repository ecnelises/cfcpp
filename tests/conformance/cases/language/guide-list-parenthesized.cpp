/* cf-test
purpose = "Handle a braced argument in a parenthesized expression list."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T> x, int i = 0) : n(x.size() + i) {}
};
int main() {
  X x({1, 2}, 40);
  return x.n;
}
