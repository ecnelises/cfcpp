/* cf-test
purpose = "Function parameter scope extends through a trailing return type"
clauses = ["dcl.fct", "basic.scope.param"]
mode = "run"
result = 42
*/
using Sig = auto(int x) noexcept(sizeof(x) > 0) -> decltype(x);
using Ptr = auto (*)(int x) noexcept -> decltype(x);
int f(int x) noexcept { return x; }
int main() {
  Sig *p = f;
  Ptr q = p;
  return q(42);
}
