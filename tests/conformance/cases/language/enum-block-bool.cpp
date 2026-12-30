/* cf-test
purpose = "Use both representable values of a bool underlying type."
clauses = ["stmt.label", "dcl.enum"]
mode = "run"
result = 42
*/
int main() {
  enum : bool { a = false, b = true };
  return b + 41;
}
