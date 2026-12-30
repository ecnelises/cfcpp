/* cf-test
purpose = "Preserve the alignment of a local variable at a goto target."
clauses = ["stmt.dcl", "dcl.align"]
mode = "run"
result = 42
*/
void set(int &v) { v = 42; }
int test(int n) {
  if (n)
    goto target;
  alignas(32) int x;
  return 3;
target: {
  set(x);
  return x;
}
}
int main() { return test(1); }
