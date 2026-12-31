/* cf-test
purpose = "Use void conversions as the initializer and increment of a loop."
clauses = ["expr.type.conv"]
mode = "run"
result = 42
*/
int main() {
  int n = 2;
  for (void(); n > 0; void(--n)) {
  }
  return 42;
}
