/* cf-test
purpose = "Use a list constructor for copy-list-initialization."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T> x, int v = 21) : n(v * x.size()) {}
};
int main() {
  X x = {1, 2};
  return x.n;
}
