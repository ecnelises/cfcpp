/* cf-test
purpose = "Permit a discarded call with only a function declaration."
clauses = ["basic.def.odr", "stmt.if"]
mode = "run"
result = 42
*/
int g();
int main() {
  if constexpr (false) {
    return g();
  }
  return 42;
}
