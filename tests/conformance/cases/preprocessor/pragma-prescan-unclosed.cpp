/* cf-test
purpose = "An incomplete invocation can receive the rest of its tokens from the enclosing replacement."
clauses = ["cpp.pragma.op", "cpp.rescan"]
mode = "run"
result = 42
*/
#define BEGIN _Pragma(
#define FINISH(x) x "example" )
FINISH(BEGIN)
int main() { return 42; }
