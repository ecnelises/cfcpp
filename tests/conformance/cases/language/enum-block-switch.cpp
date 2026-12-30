/* cf-test
purpose = "Declare the condition source in a switch initializer."
clauses = ["stmt.pre", "stmt.switch"]
mode = "run"
result = 42
*/
int main() {
  switch (enum : unsigned{A = 42} k = A; k) {
  case A:
    return A;
  default:
    return 0;
  }
}
