/* cf-test
purpose = "Redeclaring the same block function does not add a second overload candidate."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "run"
result = 42
*/
int next(int value) { return value + 1; }
int main() {
  int next(int);
  int next(int value = 41);
  int next(int other);
  return next();
}
