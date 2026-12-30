/* cf-test
purpose = "Bind to the inherited field of a temporary in a constant expression."
clauses = ["class.temporary", "expr.const"]
mode = "run"
result = 42
*/
struct B {
  int i;
};
struct D : B {};
constexpr const int &v = D{{42}}.i;
int main() { return v; }
