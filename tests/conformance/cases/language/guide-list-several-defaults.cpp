/* cf-test
purpose = "Match an initializer list followed by two defaulted parameters."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T> x, int i = 1, int j = 39) : n(x.size() * i + j) {}
};
int main() {
  X x{1, 2, 3};
  return x.n;
}
