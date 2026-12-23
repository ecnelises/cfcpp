/* cf-test
purpose = "Deduce a braced first argument and an obligatory scalar argument in phase two."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T> x, int i) : n(x.size() + i) {}
};
int main() {
  X x{{10, 20}, 40};
  return x.n;
}
