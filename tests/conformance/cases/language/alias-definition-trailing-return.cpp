/* cf-test
purpose = "Name a function type completed by a trailing return type."
clauses = ["dcl.typedef", "dcl.fct"]
mode = "run"
result = 42
*/
using F = auto(int) -> int;
int f(int x) { return x; }
int main() {
  F *p = f;
  return p(42);
}
