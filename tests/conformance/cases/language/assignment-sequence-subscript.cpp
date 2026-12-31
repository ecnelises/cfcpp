/* cf-test
purpose = "Compute the destination subscript after the right operand changes the index."
clauses = ["intro.execution", "expr.ass"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign"]
*/
int main() {
  int a[] = {10, 40};
  int i = 0;
  a[i] += (i = 1, 2);
  return a[1];
}
