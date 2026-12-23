/* cf-test
purpose = "Use list initialization for an empty list without a default constructor."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T = int> struct X {
  int n;
  X(std::initializer_list<T> l) : n(42 + l.size()) {}
};
int main() {
  X x{};
  return x.n;
}
