/* cf-test
purpose = "Pass an intervening scalar to a function by reference."
clauses = ["stmt.switch", "dcl.init.ref"]
mode = "run"
result = 42
*/
void set(int &v) { v = 42; }
int test(int n) {
  switch (n) {
  case 0:
    int x;
    break;
  case 1: {
    set(x);
    return x;
  }
  }
  return 0;
}
int main() { return test(1); }
