/* cf-test
purpose = "Pass a byte through an indirect call and its result object."
clauses = ["basic.indet", "expr.call"]
mode = "run"
result = 42
*/
unsigned char f(unsigned char x) { return x; }
int main() {
  unsigned char x;
  auto p = f;
  unsigned char z = p(x);
  z = 42;
  return z;
}
