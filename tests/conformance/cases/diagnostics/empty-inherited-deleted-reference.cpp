/* cf-test
purpose = "Diagnose deletion even when binding the result to a const reference."
clauses = ["class.default.ctor", "over.ics.list"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
#include <initializer_list>
struct B {
  int n;
  B(std::initializer_list<int>) : n(42) {}
};
struct D : B {
  using B::B;
};
int take(const D &d) { return d.n; }
int main() { return take({}); } // cf-fail
