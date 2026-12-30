/* cf-test
purpose = "Require name lookup for the operand of a discarded placeholder return."
clauses = ["dcl.spec.auto", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct X {};
auto f() {
  if constexpr (false) {
    return missing; // cf-fail
  }
  return 42;
}
int main() { return f(); }
