/* cf-test
purpose = "Match a user-defined list guide with a default argument."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<int>, int i = 0) : n(42) {}
};
X(std::initializer_list<int>, long l = 0) -> X<bool>;
int main() {
  X x{1, 2, 3};
  X<bool> &y = x;
  return y.n;
}
