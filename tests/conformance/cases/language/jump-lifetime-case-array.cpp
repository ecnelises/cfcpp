/* cf-test
purpose = "Write to an element of an intervening array."
clauses = ["stmt.switch", "dcl.array"]
mode = "run"
result = 42
*/
int test(int n) {
  switch (n) {
  case 0:
    int a[3];
    break;
  case 1: {
    a[1] = 42;
    return a[1];
  }
  }
  return 0;
}
int main() { return test(1); }
