/* cf-test
purpose = "Escalate a lambda with a concrete reflection parameter before the call is lowered."
clauses = ["basic.types.general", "expr.const.imm", "expr.prim.lambda.closure"]
years = [26]
mode = "run"
result = 42
*/
auto f = [](decltype(^^::), int n) { return n; };
int main() { return f(^^int, 42); }
