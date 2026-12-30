/* cf-test
purpose = "Recover an object from its wide integer representation through two type aliases."
clauses = ["expr.cast", "expr.type.conv", "expr.reinterpret.cast"]
mode = "run"
result = 42
*/
int main() {
  int x = 42;
  using T = unsigned long long;
  using P = int *;
  return *P(T(&x));
}
