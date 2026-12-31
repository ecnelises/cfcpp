/* cf-test
purpose = "Evaluate a void conversion in a constexpr lambda."
clauses = ["expr.type.conv", "expr.const"]
mode = "run"
result = 42
*/
int main() {
  constexpr auto test = []() { return (void(), 42); };
  static_assert(test() == 42);
  return 42;
}
