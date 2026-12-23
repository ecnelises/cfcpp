/* cf-test
purpose = "An unevaluated default argument sees the parameter shadowing a global name."
clauses = ["basic.scope.param","dcl.fct.default"]
mode = "run"
result = 42
*/
long item;
int plus(int item, int value = sizeof(item)) { return value + item; }
int main() { return plus(38); }
