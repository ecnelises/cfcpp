/* cf-test
purpose = "Evaluate an empty conversion to void without materializing a constant."
clauses = ["expr.type.conv"]
mode = "run"
result = 42
*/
int main() {
  void();
  return 42;
}
