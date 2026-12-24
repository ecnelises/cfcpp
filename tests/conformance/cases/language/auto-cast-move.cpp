/* cf-test
purpose = "Move an xvalue into the result object."
clauses = ["expr.type.conv", "dcl.type.auto.deduct", "class.copy.ctor"]
mode = "run"
result = 42
years = [23, 26]
*/
struct C {
  int n;
  C(int n) : n(n) {}
  C(C &&c) : n(c.n) { c.n = 1; }
};
int main() {
  C c(41);
  C m = auto(static_cast<C &&>(c));
  return c.n + m.n;
}
