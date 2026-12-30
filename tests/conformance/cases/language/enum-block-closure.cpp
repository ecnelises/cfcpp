/* cf-test
purpose = "Declare a fixed-base enum inside a lambda body."
clauses = ["stmt.label", "expr.prim.lambda"]
mode = "run"
result = 42
*/
int main() {
  return []() {
    enum : unsigned { A = 42 };
    return A;
  }();
}
