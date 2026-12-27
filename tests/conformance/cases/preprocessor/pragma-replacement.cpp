/* cf-test
purpose = "Execute an operator produced by stringizing a macro argument, removing it from the replacement list."
clauses = ["cpp.pragma.op", "cpp.rescan", "cpp.stringize"]
mode = "run"
result = 42
*/
#define DIRECTIVE(x) _Pragma(#x)
#define LIST(x) DIRECTIVE(listing on #x)
int main() {
  LIST(one + two)
  return 42;
}
