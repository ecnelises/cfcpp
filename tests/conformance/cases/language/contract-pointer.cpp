/* cf-test
purpose = "Check a precondition on an indirect call before the target body runs."
clauses = ["dcl.contract.func", "expr.call", "basic.contract.eval"]
mode = "run"
result = 42
years = [26]
*/
int mark;
bool count() {
  ++mark;
  return true;
}
int invoke(int n) pre(count()) post(count()) { return n; }
int main() {
  int (*call)(int) = invoke;
  int n = call(40);
  return n + mark;
}
