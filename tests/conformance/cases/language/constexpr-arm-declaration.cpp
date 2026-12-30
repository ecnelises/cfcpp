/* cf-test
purpose = "Type check an ordinary local declaration in the discarded branch."
clauses = ["stmt.if", "stmt.dcl"]
mode = "run"
result = 42
*/
int main() {
  int v = 42;
  if constexpr (false) {
    auto x = 1;
    return x;
  }
  return v;
}
