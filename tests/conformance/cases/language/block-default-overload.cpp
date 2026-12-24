/* cf-test
purpose = "Use the block parameter list independently for each member of an overload set."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "run"
result = 42
*/
int select(int i = 0) { return 1; }
int select(long l) { return int(l); }
int main() {
  int select(int);
  int select(long = 42);
  return select();
}
