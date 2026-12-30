/* cf-test
purpose = "Preserve extended alignment on the addressable slot."
clauses = ["stmt.switch", "dcl.align"]
mode = "run"
result = 42
*/
void set(int &v) { v = 42; }
int test(int n) {
  switch (n) {
  case 0:
    alignas(32) int x;
    break;
  case 1: {
    set(x);
    return x;
  }
  }
  return 0;
}
int main() { return test(1); }
