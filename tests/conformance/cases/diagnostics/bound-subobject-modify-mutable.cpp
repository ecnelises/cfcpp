/* cf-test
purpose = "Reject modification of the mutable field in an unrelated constant expression."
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
constexpr int value = ++b.n; // cf-fail
int main() { return value; }
