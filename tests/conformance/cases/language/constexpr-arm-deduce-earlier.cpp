/* cf-test
purpose = "Ignore a string return even after a non-discarded return has fixed the type."
clauses = ["dcl.spec.auto", "stmt.if"]
mode = "run"
result = 42
*/
struct X {};
auto f() {
  return 42;
  if constexpr (false) {
    return "x";
  }
}
int main() { return f(); }
