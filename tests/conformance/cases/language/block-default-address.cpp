/* cf-test
purpose = "Taking the address of a block declaration designates the same function as the outer definition."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "run"
result = 42
*/
int plus(int n = 2) { return n + 10; }
int main() {
  int plus(int = 20);
  auto p = &plus;
  return p == &::plus ? plus() + p(2) : 1;
}
