/* cf-test
purpose = "Keep noreturn with its overload across a redeclaration and permit an exceptional exit"
clauses = ["dcl.attr.noreturn", "except.throw"]
mode = "run"
result = 42
*/
int f() { return 2; }
[[noreturn]] void f(int);
void f(int n) { throw n; }
int main() {
  try { f(40); }
  catch (int n) { return n + f(); }
  return 0;
}
