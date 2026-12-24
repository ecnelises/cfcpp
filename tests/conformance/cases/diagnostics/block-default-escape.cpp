/* cf-test
purpose = "A default declared inside a block is unavailable after leaving it."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int);
int main() {
  {
    int f(int = 42);
  }
  return f(); // cf-fail
}
