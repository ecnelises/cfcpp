/* cf-test
purpose = "Reject reading an inherited mutable field through a reference."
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
constexpr const B &b = d;
constexpr int j = b.n; // cf-fail
int main() { return j; }
