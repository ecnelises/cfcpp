/* cf-test
purpose = "Enter the scope of an uninitialized scalar."
clauses = ["stmt.dcl", "stmt.goto"]
mode = "run"
result = 42
*/
int test(int n) {
  if (n)
    goto target;
  int x;
  return 3;
target: {
  x = 42;
  return x;
}
}
int main() { return test(1); }
