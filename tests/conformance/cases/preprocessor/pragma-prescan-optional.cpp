/* cf-test
purpose = "A pragma operator is a nonempty token sequence during variadic argument substitution."
clauses = ["cpp.pragma.op", "cpp.rescan", "cpp.subst"]
mode = "run"
result = 42
*/
#define VALUE(...) 40 __VA_OPT__(+ 2)
int main() { return VALUE(_Pragma("example")); }
