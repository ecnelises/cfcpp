/* cf-test
purpose = "Use an explicit result type from a non-template empty list guide."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T>) : n(42) {}
};
X(std::initializer_list<int>) -> X<int>;
int main() {
  X x{};
  return x.n;
}
