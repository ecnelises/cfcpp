/* cf-test
purpose = "A parenthesized comma-expression supplies one built-in index"
clauses = ["expr.sub","expr.comma"]
mode = "run"
result = 42
*/
int main() {
  int a[2] = {0, 42};
  return a[(0, 1)];
}
