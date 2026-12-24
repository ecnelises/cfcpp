/* cf-test
purpose = "Use an earlier trailing default even if a later definition adds a leading one."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "run"
result = 42
*/
int add(int x, int y = 20);
int add(int x = 22, int y) { return x + y; }
int main() { return add(); }
