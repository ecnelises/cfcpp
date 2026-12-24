/* cf-test
purpose = "A qualified call uses the namespace declaration even in a block that declares the same function."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "run"
result = 42
*/
namespace N {
int f(int i = 40) { return i; }
int test() {
  int f(int i = 2);
  return f() + N::f();
}
} // namespace N
int main() { return N::test(); }
