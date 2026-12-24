/* cf-test
purpose = "Select a byte bit field before propagating its value."
clauses = ["basic.indet", "class.bit", "expr.cond"]
mode = "run"
result = 42
*/
struct S {
  unsigned char a : 3, b : 4;
};
int f(bool x) {
  S s;
  unsigned char z = x ? s.a : s.b;
  z = 42;
  return z;
}
int main() { return f(true) + f(false) - 42; }
