/* cf-test
purpose = "Hide an outer enumerator in a nested block."
clauses = ["stmt.label", "basic.scope.block"]
mode = "run"
result = 42
*/
int main() {
  enum : unsigned { A = 40 };
  {
    enum : unsigned { A = 42 };
    return A;
  }
}
