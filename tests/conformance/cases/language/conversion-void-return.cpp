/* cf-test
purpose = "Allow a void function to return an empty conversion."
clauses = ["expr.type.conv", "stmt.return"]
mode = "run"
result = 42
*/
int main() {
  auto fn = []() -> void { return void(); };
  fn();
  return 42;
}
