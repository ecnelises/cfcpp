/* cf-test
purpose = "After expression fallback an enclosing parameter stops hiding a namespace object."
clauses = ["basic.scope.block", "basic.scope.param", "expr.type.conv"]
mode = "run"
result = 42
*/
int value = 40;
int next(int value) { return (int(value) + 1); }
int main() { return value + next(1); }
