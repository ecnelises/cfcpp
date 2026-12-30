/* cf-test
purpose = "Bind a reference to an intervening local."
clauses = ["stmt.dcl", "dcl.init.ref"]
mode = "run"
result = 42
*/
void set(int &v) { v = 42; }
int test(int n) {
  if (n)
    goto target;
  int x;
  return 3;
target: {
  set(x);
  return x;
}
}
int main() { return test(1); }
