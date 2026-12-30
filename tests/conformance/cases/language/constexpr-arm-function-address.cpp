/* cf-test
purpose = "Permit an undefined ordinary function used through a discarded local pointer."
clauses = ["basic.def.odr", "expr.unary.op"]
mode = "run"
result = 42
*/
void g(int);
int main() {
  if constexpr (false) {
    auto p = &g;
    p(3);
  }
  return 42;
}
