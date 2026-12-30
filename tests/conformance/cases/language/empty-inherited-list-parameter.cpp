/* cf-test
purpose = "An inherited initializer-list constructor with a trailing default argument does not override default construction."
clauses = ["class.default.ctor", "over.match.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n;
  B() : n(42) {}
  B(std::initializer_list<int>, int = 1) : n(0) {}
};
struct D : B {
  using B::B;
};
int take(const D &d) { return d.n; }
int main() { return take({}); }
