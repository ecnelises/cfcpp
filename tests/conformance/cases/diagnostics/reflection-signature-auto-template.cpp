/* cf-test
purpose = "A function template without constexpr cannot deduce a consteval-only result."
clauses = ["basic.types.general", "expr.const.imm", "dcl.spec.auto", "temp.inst"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
template<class T> auto f() { return T{}; } // cf-fail
using U = decltype(f<decltype(^^::)>());
int main() { return 42; }
