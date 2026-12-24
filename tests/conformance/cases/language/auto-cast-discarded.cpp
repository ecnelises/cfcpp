/* cf-test
purpose = "Evaluate the operand in a discarded parenthesized conversion."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
int main() {
  int i = 41;
  auto(++i);
  return i;
}
