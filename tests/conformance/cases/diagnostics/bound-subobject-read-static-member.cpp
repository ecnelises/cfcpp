/* cf-test
purpose = "Reject reading the non-constant field through a constant reference."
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
constexpr const int &n = d.n;
constexpr int i = n; // cf-fail
int main() { return i + 2; }
