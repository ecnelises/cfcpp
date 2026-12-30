/* cf-test
purpose = "Distinguish the default entry from the preceding case."
clauses = ["stmt.switch"]
mode = "run"
result = 42
*/
void set(int &v) { v = 42; }
int test(int n) {
  switch (n) {
  case 0:
    int x;
    break;
  case 1:
    set(x);
    return x;
  default:
    set(x);
    return x;
  }
  return 1;
}
int main() { return test(1); }
