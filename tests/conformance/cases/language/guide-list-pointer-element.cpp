/* cf-test
purpose = "Deduce a template parameter nested inside a pointer element."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T> struct X {
  int n;
  X(std::initializer_list<T *> i, int v = 21) : n(v * i.size()) {}
};
int main() {
  int n = 0;
  X x{&n, &n};
  X<int> &r = x;
  return r.n;
}
