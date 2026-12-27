/* cf-test
purpose = "An enclosing replacement may discard a pragma operator after prescanning the argument."
clauses = ["cpp.pragma.op", "cpp.rescan", "cpp.subst"]
mode = "run"
result = 42
*/
#define VALUE 1
#pragma push_macro("VALUE")
#undef VALUE
#define VALUE 42
#define IGNORE(x)
#define FORWARD(x) IGNORE(x)
FORWARD(_Pragma("pop_macro(\"VALUE\")"))
constexpr int result = VALUE;
#pragma pop_macro("VALUE")
int main() { return result; }
