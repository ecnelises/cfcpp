/* cf-test
purpose = "A specialization with a deduced consteval-only result can become immediate."
clauses = ["basic.types.general", "expr.const.imm", "dcl.spec.auto", "temp.inst"]
years = [26]
mode = "run"
result = 42
*/
template<class T> constexpr auto f() { return T{}; }
using U = decltype(f<decltype(^^::)>());
int main() { return 42; }
