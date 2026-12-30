/* cf-test
purpose = "Jump across a declaration that introduces no object."
clauses = ["stmt.label", "stmt.goto"]
mode = "run"
result = 42
*/
int main() {
  goto valid;
  enum : unsigned { A = 42 };
valid:
  return A;
}
