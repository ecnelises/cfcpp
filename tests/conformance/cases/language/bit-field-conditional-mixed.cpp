/* cf-test
purpose = "An ordinary member can be selected by a bit-field conditional."
clauses = ["class.bit","expr.cond"]
mode = "run"
result = 42
*/
struct X {
  unsigned a : 5, b;
};
int main() {
  X x{2, 3};
  bool c = false;
  (c ? x.a : x.b) = 40;
  return x.a + x.b;
}
