/* cf-test
purpose = "Keep the identity cast for the type of nullptr."
clauses = ["expr.reinterpret.cast", "expr.cast"]
mode = "run"
result = 42
*/
using Null = decltype(nullptr);
int main() {
  auto u = (Null) nullptr;
  return 42;
}
