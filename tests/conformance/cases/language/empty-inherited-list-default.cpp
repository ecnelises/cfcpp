/* cf-test
purpose = "A base initializer-list parameter can itself have a default argument."
clauses = ["class.default.ctor", "over.match.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n = 42;
  B(std::initializer_list<int> l = {}) : n(42) {}
};
struct D : B {
  D(int, int);
  using B::B;
};
int take(D d) { return d.n; }
int main() { return take({}); }
