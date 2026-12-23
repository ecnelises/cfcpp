/* cf-test
purpose = "A glvalue conditional reads the selected field with its actual width and position."
clauses = ["class.bit","expr.cond"]
mode = "run"
result = 42
*/
struct X {
  unsigned a : 5, b : 6;
};
int main() {
  X x{1, 41};
  bool c = false;
  return (c ? x.a : x.b) + x.a;
}
