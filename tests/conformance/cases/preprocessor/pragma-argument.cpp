/* cf-test
purpose = "Expand a macro naming a string literal before destringizing the pragma operand."
clauses = ["cpp.pragma.op", "cpp.rescan"]
mode = "run"
result = 42
*/
#define TEXT "example (a,b)"
#define APPLY(op) op(TEXT)
int main() { return APPLY(_Pragma) 42; }
