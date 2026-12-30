/* cf-test
purpose = "Bind an empty list to a reference using a base constructor template."
clauses = ["over.match.list", "over.ics.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct B {
  int n;
  template<class T = int> B() : n(42) {}
  B(std::initializer_list<int>) : n(0) {}
};
struct D : B {
  using B::B;
};
int take(const D &d) { return d.n; }
int main() { return take({}); }
