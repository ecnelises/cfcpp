/* cf-test
purpose = "Permit ordinary lookup of an enum through its own alias."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
int main() {
  enum S { ok };
  using S = S;
  S *p;
  return 42;
}
