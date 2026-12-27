/* cf-test
purpose = "Execute a pragma produced by macro replacement and restore the prior object-like definition."
clauses = ["cpp.pragma.op", "cpp.pragma", "cpp.rescan"]
mode = "run"
result = 42
*/
#define VALUE 40
#define SAVE(name) _Pragma(#name)
SAVE(push_macro("VALUE"))
#undef VALUE
#define VALUE 2
constexpr int increment = VALUE;
_Pragma("pop_macro(\"VALUE\")")
int main() { return VALUE + increment; }
