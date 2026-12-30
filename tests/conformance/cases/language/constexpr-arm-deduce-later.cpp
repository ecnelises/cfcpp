/* cf-test
purpose = "Ignore a string return that precedes the first non-discarded return."
clauses = ["dcl.spec.auto", "stmt.if"]
mode = "run"
result = 42
*/
struct X {};
auto f() {
  if constexpr (false) {
    return "x";
  }
  return 42;
}
int main() { return f(); }
