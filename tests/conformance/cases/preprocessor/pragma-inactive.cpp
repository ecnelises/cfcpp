/* cf-test
purpose = "Skip malformed pragma operators in inactive groups, unused arguments and an omitted replacement list."
clauses = ["cpp.pragma.op", "cpp.cond", "cpp.subst"]
mode = "run"
result = 42
*/
#if 0
_Pragma(bad)
#endif
#define IGNORE(x) 42
#define BAD _Pragma()
int main() { return IGNORE(_Pragma(0)); }
