/* cf-test
purpose = "Process a pragma operator after macro replacement supplies its parentheses."
clauses = ["cpp.pragma.op", "cpp.rescan"]
mode = "run"
result = 42
*/
#define OPEN (
#define CLOSE )
#define TEXT "unrecognized example"
_Pragma OPEN TEXT CLOSE
int main() { return 42; }
