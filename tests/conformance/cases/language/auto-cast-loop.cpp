/* cf-test
purpose = "Evaluate a discarded conversion in a loop initializer."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
int main() {
  int i = 41;
  for (auto{++i}; i < 42;) {
  }
  return i;
}
