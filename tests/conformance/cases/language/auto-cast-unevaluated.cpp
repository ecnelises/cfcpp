/* cf-test
purpose = "Avoid evaluating the operand of an auto conversion in sizeof."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
int main() {
  int i = 42;
  static_assert(sizeof(auto(++i)) == sizeof(int));
  return i;
}
