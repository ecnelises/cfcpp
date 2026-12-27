/* cf-test
purpose = "Rescan each substituted occurrence of a pragma operator that restores an earlier definition."
clauses = ["cpp.pragma.op", "cpp.rescan", "cpp.subst"]
mode = "run"
result = 42
*/
#define VALUE 42
#pragma push_macro("VALUE")
#undef VALUE
#define VALUE 2
#pragma push_macro("VALUE")
#undef VALUE
#define VALUE 1
#define TWICE(x) x x
TWICE(_Pragma("pop_macro(\"VALUE\")"))
int main() { return VALUE; }
