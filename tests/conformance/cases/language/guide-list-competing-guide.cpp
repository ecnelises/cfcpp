/* cf-test
purpose = "Do not rank an ordinary user guide against a viable list guide."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T> l, int i = 0) : n(42) {}
  X(T, T) : n(1) {}
};
X(int, int) -> X<long>;
int main() {
  X x{1, 2};
  X<int> &y = x;
  return y.n;
}
