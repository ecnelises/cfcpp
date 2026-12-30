/* cf-test
purpose = "Preserve a likelihood attribute on a case or default label."
clauses = ["stmt.pre", "stmt.switch"]
mode = "run"
result = 42
*/
int main() {
  int x = 42;
  switch (x) {
  [[likely]] case 42:
    return x;
  [[unlikely]] default:
    return 0;
  }
}
