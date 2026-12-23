/* cf-test
purpose = "Reject an immediate address passed to an ordinary function."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.immediate.address"
*/
consteval int twice(int i) { return i * 2; }
int run(int (*p)(int)) { return p(21); }
int main() { return run(&twice); } // cf-fail
