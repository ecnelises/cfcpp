/* cf-test
purpose = "A named virtual conversion dispatches to the final overrider."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct B {
  virtual operator int() const { return 1; }
};
struct D : B {
  operator int() const override { return 42; }
};
int main() {
  D d;
  B &b = d;
  return b.operator int();
}
