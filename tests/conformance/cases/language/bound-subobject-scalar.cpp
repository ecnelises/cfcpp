/* cf-test
purpose = "Export a constant reference to a subobject at a nonzero offset."
clauses = ["class.temporary", "expr.const"]
mode = "run"
result = 42
*/
struct C {
  int a;
  int n;
};
constexpr const int &v = C{1, 42}.n;
int main() { return v; }
