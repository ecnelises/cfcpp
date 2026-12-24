/* cf-test
purpose = "Pass object prvalues to an rvalue reference overload."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
struct C {
  int n;
};
int take(C &) { return 1; }
int take(C &&c) { return c.n; }
int main() {
  C c{21};
  return take(auto(c)) + take(auto{c});
}
