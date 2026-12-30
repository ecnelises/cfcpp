/* cf-test
purpose = "Reject reading a non-constant base through a valid constant pointer."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct B {
  int n;
};
struct D : B {
  int extra;
};
D d{{40}, 2};
constexpr const B *p = &d;
constexpr int n = p->n; // cf-fail
int main() { return n + 2; }
