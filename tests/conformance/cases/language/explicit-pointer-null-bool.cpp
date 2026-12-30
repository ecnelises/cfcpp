/* cf-test
purpose = "Allow direct functional initialization of bool from nullptr."
clauses = ["expr.reinterpret.cast", "expr.type.conv"]
mode = "run"
result = 42
*/
int main() {
  auto u = bool(nullptr);
  return 42;
}
