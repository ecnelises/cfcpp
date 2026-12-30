/* cf-test
purpose = "Make both declarators available at a later label."
clauses = ["stmt.dcl", "stmt.goto"]
mode = "run"
result = 42
*/
int test(int n) {
  if (n)
    goto target;
  int x, y;
  return 3;
target: {
  x = 40;
  y = 2;
  return x + y;
}
}
int main() { return test(1); }
