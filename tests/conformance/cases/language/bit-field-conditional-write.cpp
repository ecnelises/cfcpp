/* cf-test
purpose = "Compound assignment through a conditional updates only the selected field."
clauses = ["class.bit","expr.cond"]
mode = "run"
result = 42
*/
struct X {
  unsigned a : 5, b : 6;
};
int main() {
  X x{1, 39};
  bool c = false;
  (c ? x.a : x.b) += 2;
  return x.a + x.b;
}
