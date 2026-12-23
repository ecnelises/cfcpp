/* cf-test
purpose = "Retry with mixed argument types, then list-initialize the selected specialization."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T>, int x = 0) : n(x + 42) {}
  X(T, long) : n(0) {}
};
int main() {
  X x{1, 2L};
  X<int> &r = x;
  return r.n;
}
