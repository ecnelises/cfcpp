/* cf-test
purpose = "Keep a copied object independent of its source."
clauses = ["expr.type.conv", "dcl.type.auto.deduct", "class.copy.ctor"]
mode = "run"
result = 42
years = [23, 26]
*/
struct C {
  int n;
};
int main() {
  C c{42};
  auto x = auto{c};
  x.n = 0;
  return c.n;
}
