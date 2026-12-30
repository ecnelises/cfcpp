/* cf-test
purpose = "Enter the scope of an uninitialized array."
clauses = ["stmt.dcl", "dcl.array"]
mode = "run"
result = 42
*/
int test(int n) {
  if (n)
    goto target;
  int a[3];
  return 3;
target: {
  a[1] = 42;
  return a[1];
}
}
int main() { return test(1); }
