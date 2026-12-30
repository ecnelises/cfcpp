/* cf-test
purpose = "Initialize a pointer by assignment after dispatch."
clauses = ["stmt.switch", "basic.life"]
mode = "run"
result = 42
*/
int test(int n) {
  switch (n) {
  case 0:
    int *p;
    break;
  case 1: {
    int s = 42;
    p = &s;
    return *p;
  }
  }
  return 0;
}
int main() { return test(1); }
