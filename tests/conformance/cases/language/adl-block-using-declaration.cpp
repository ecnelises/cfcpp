/* cf-test
purpose = "A using-declaration at block scope permits argument-dependent lookup, a local function declaration suppresses it."
clauses = ["basic.lookup.argdep", "basic.scope.block", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace ns {
  struct A {};
  int f(A, int) { return 40; }
}
int f(ns::A, double) { return 2; }
int main() {
  ns::A value;
  int n = 0;
  { using ::f; n += f(value, 0); }
  { int f(ns::A, double); n += f(value, 0); }
  return n;
}
