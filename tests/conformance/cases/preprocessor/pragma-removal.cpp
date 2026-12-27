/* cf-test
purpose = "A pragma produced by substitution can separate tokens without pasting the surrounding preprocessing tokens."
clauses = ["cpp.pragma.op", "cpp.rescan"]
mode = "run"
result = 42
*/
#define DIRECTIVE _Pragma("vendor setting")
int main() {
  int n = 40;
  return n +DIRECTIVE+ 2;
}
