/* cf-test
purpose = "Modify an int through its corresponding unsigned lvalue."
clauses = ["expr.cast", "expr.reinterpret.cast"]
mode = "run"
result = 42
*/
int main() {
  int x = 40;
  unsigned &r = (unsigned &)x;
  r += 2;
  return x;
}
