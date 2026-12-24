/* cf-test
purpose = "Use an explicit copy constructor in both forms of auto conversion."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
struct C {
  int n;
  C(int n) : n(n) {}
  explicit C(const C &c) : n(c.n + 1) {}
};
int main() {
  C c(20);
  return auto(c).n + auto{c}.n;
}
