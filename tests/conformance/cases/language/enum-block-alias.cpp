/* cf-test
purpose = "Look up a local type alias as the underlying type."
clauses = ["stmt.label", "dcl.typedef"]
mode = "run"
result = 42
*/
int main() {
  using Key = unsigned;
  enum : Key { A = 42 };
  return A;
}
