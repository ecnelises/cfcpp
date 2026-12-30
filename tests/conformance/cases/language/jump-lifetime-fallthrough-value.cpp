/* cf-test
purpose = "Distinguish dispatch and fallthrough in the same function."
clauses = ["stmt.switch", "basic.life"]
mode = "run"
result = 42
*/
int entry(int key) {
  int n = 0;
  switch (key) {
  case 0:
    int i;
    i = 19;
    n = 1;
    [[fallthrough]];
  case 1:
    if (n == 0)
      i = 23;
    return i;
  }
  return 0;
}
int main() { return entry(0) + entry(1); }
