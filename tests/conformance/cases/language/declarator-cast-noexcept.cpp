/* cf-test
purpose = "A noexcept function pointer remains a parameter even with a parenthesized identifier."
clauses = ["dcl.ambig.res", "dcl.init", "expr.type.conv"]
mode = "run"
result = 42
*/
int read() noexcept { return 42; }
int call(int (*p)() noexcept) { return p(); }
int main() {
  int call(int (*f)() noexcept);
  return call(read);
}
