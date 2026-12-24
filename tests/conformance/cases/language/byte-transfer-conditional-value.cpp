/* cf-test
purpose = "Propagate a prvalue byte through the selected arm."
clauses = ["basic.indet", "expr.cond"]
mode = "run"
result = 42
*/
int f(bool cond) {
  unsigned char x;
  unsigned char z = cond ? x : static_cast<unsigned char>(42);
  if (cond)
    z = 42;
  return z;
}
int main() { return f(false) == 42 ? f(true) : 0; }
