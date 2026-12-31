/* cf-test
purpose = "Finish the postfix increment before reading the destination."
clauses = ["intro.execution", "expr.ass"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign"]
*/
int main() {
  int a = 20;
  a += a++;
  return a + 1;
}
