/* cf-test
purpose = "Omit a discarded static local initializer from runtime code."
clauses = ["basic.def.odr", "stmt.dcl"]
mode = "run"
result = 42
*/
int init();
int main() {
  if constexpr (false) {
    static int n = init();
    return n;
  }
  return 42;
}
