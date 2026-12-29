/* cf-test
purpose = "Modify an unsigned int through its corresponding signed lvalue."
clauses = ["expr.cast", "expr.reinterpret.cast"]
mode = "run"
result = 42
*/
int main() {
  unsigned x = 40;
  int &r = (int &)x;
  r += 2;
  return x;
}
