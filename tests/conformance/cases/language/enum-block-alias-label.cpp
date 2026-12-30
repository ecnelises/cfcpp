/* cf-test
purpose = "Keep labels independent of a type alias in the same block."
clauses = ["stmt.label", "dcl.typedef"]
mode = "run"
result = 42
*/
int main() {
  using Tag = int;
  goto Tag;
Tag:
  return Tag(42);
}
