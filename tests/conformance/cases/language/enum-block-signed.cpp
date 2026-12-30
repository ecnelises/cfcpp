/* cf-test
purpose = "Preserve a negative enumerator with a signed character base."
clauses = ["stmt.label", "dcl.enum"]
mode = "run"
result = 42
*/
int main() {
  enum : signed char { start = -1 };
  return 43 + start;
}
