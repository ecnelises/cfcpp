/* cf-test
purpose = "A discarded increment cannot modify a local variable."
clauses = ["stmt.if", "expr.pre.incr"]
mode = "run"
result = 42
*/
int main() {
  int v = 42;
  if constexpr (false) {
    ++v;
  }
  return v;
}
