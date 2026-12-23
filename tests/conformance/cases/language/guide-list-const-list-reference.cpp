/* cf-test
purpose = "Bind a whole braced list to a const initializer list reference."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(const std::initializer_list<T> &x, int i = 21) : n(x.size() * i) {}
};
int main() {
  X x{1, 2};
  return x.n;
}
