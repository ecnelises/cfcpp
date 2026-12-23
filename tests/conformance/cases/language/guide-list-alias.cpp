/* cf-test
purpose = "Identify a list constructor through a member alias."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  using L = std::initializer_list<T>;
  int n;
  X(L x, int i = 14) : n(x.size() * i) {}
};
int main() {
  X x{1, 2, 3};
  return x.n;
}
