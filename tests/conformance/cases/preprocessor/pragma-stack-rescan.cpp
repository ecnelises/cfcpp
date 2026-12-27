/* cf-test
purpose = "Restoring a definition during argument expansion preserves the replacement list of the active invocation."
clauses = ["cpp.pragma.op", "cpp.rescan", "cpp.pragma"]
mode = "run"
result = 42
*/
#define F 38
#pragma push_macro("F")
#undef F
#define F(x) x + 2
int main() { return F(_Pragma("pop_macro(\"F\")") 2) + F; }
