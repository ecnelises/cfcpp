/* cf-test
purpose = "Preserve the address of an active object across fallthrough."
clauses = ["stmt.switch", "basic.life"]
mode = "run"
result = 42
*/
int main() {
  int *p = nullptr;
  switch (0) {
  case 0:
    int n;
    n = 40;
    p = &n;
    [[fallthrough]];
  case 1:
    if (p != &n)
      return 1;
    n += 2;
    return *p;
  }
  return 0;
}
