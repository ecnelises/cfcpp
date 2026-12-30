/* cf-test
purpose = "Parse a declaration immediately after an ordinary identifier label."
clauses = ["stmt.label", "stmt.goto"]
mode = "run"
result = 42
*/
int main() {
  int n = 0;
  goto ready;
ready:
  enum : int { A = 42 };
  n += A;
  return n;
}
