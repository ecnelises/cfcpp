/* cf-test
purpose = "Accept an attribute in the enum head."
clauses = ["stmt.label", "dcl.enum"]
mode = "run"
result = 42
*/
int main() {
  enum [[maybe_unused]] : unsigned { A = 42 };
  return A;
}
