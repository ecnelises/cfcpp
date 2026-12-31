/* cf-test
purpose = "Evaluate the right operand before invoking the destination conversion exactly once."
clauses = ["intro.execution", "expr.ass"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign"]
*/
int calls = 0;
struct V {
  int i = 40;
  operator int &() {
    calls = calls * 10 + 1;
    return i;
  }
};
int rhs() {
  calls = calls * 10 + 2;
  return 2;
}
int main() {
  V x;
  int &r = (x += rhs());
  if (&r != &x.i || calls != 21)
    return calls;
  return r;
}
