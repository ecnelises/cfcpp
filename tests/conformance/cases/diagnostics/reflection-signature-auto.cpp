/* cf-test
purpose = "Check an ordinary function after deducing its reflection result."
clauses = ["basic.types.general", "expr.const.imm", "dcl.spec.auto"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
auto f() { return ^^int; } // cf-fail
int main() { return 42; }
