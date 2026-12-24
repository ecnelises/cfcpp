/* cf-test
purpose = "The declarations in three nested scopes supply independent defaults for one function."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "run"
result = 42
*/
int f(int n = 2) { return n; }
int main() {
  int f(int = 10);
  int result = f();
  {
    int f(int n = 30);
    result += f();
  }
  return f() == 10 ? result + ::f() : 1;
}
