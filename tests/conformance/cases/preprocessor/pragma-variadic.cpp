/* cf-test
purpose = "An omitted variadic argument drops the pragma while a present argument supplies the pragma operand."
clauses = ["cpp.pragma.op", "cpp.subst", "cpp.rescan"]
mode = "run"
result = 42
*/
#define DIRECTIVE(...) __VA_OPT__(_Pragma(#__VA_ARGS__))
int main() {
  DIRECTIVE()
  DIRECTIVE(some_feature(a, b))
  return 42;
}
