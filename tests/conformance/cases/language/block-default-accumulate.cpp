/* cf-test
purpose = "A later declaration can supply a leading argument after a trailing default has been specified."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "run"
result = 42
*/
int add(int a, int b) { return a + b; }
int main() {
  int add(int, int = 20);
  int add(int = 22, int);
  int add(int, int);
  return add();
}
