/* cf-test
purpose = "Deduce both arguments of a pair in a list element."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
#include <utility>
template <class K, class T> struct X {
  int n;
  X(std::initializer_list<std::pair<K, T>> il, int m = 21) : n(il.size() * m) {}
};
int main() {
  X x{std::pair{1, 1L}, std::pair{2, 1L}};
  X<int, long> &r = x;
  return r.n;
}
