/* cf-test
purpose = "Retain side effects of the returned expression."
clauses = ["expr.type.conv", "stmt.return"]
mode = "run"
result = 42
*/
int effects;
void touch() { ++effects; }
int main() {
  auto f = []() -> void { return void(touch()); };
  f();
  return effects == 1 ? 42 : 1;
}
