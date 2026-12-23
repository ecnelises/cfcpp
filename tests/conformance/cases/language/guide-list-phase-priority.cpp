/* cf-test
purpose = "Select a list constructor before an ordinary two-argument constructor."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T> x, int i = 21) : n(x.size() * i) {}
  X(T, T) : n(1) {}
};
int main() {
  X x{1, 2};
  return x.n;
}
