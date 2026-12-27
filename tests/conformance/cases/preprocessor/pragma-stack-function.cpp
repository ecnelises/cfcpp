/* cf-test
purpose = "Restore the complete parameter and replacement lists of a function-like macro."
clauses = ["cpp.pragma.op", "cpp.pragma", "cpp.rescan"]
mode = "run"
result = 42
*/
#define SUM(x, ...) x __VA_OPT__(+ __VA_ARGS__)
#pragma push_macro("SUM")
#undef SUM
#define SUM 2
constexpr int n = SUM;
_Pragma(L"pop_macro(\"SUM\")")
int main() { return SUM(40, n); }
