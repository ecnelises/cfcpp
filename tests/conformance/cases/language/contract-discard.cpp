/* cf-test
purpose = "Non-const parameters can appear in unevaluated and discarded operands of postconditions."
clauses = ["dcl.contract.func", "basic.def.odr", "expr.context"]
mode = "run"
result = 42
years = [26]
*/
int f(int n) post(sizeof(n) == sizeof(int)) post((n, true))
    post((void(n), true)) {
  return n;
}
int main() { return f(42); }
