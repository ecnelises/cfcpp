/* cf-test
purpose = "Separate the first block declaration from a later definition of the same function."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "run"
result = 42
*/
int test() {
  int f(int a = 30);
  return f();
}
int f(int a = 12) { return a; }
int main() { return test() + f(); }
