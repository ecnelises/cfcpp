/* cf-test
purpose = "Let an explicitly declared derived default constructor control initialization."
clauses = ["class.default.ctor", "over.ics.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n;
  B(std::initializer_list<int>) : n(0) {}
};
struct D : B {
  using B::B;
  D() : B({1}) { n = 42; }
};
int take(const D &d) { return d.n; }
int main() { return take({}); }
