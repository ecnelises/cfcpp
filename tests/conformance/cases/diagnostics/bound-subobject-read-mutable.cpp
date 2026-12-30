/* cf-test
purpose = "Reject reading an inherited mutable field through a pointer."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct B {
  mutable int n;
  int k;
};
struct D : B {
  int more;
};
constexpr D d{{10, 31}, 1};
constexpr const B *p = &d;
constexpr int j = p->n; // cf-fail
int main() { return j; }
