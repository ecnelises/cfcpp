/* cf-test
purpose = "Allow repeated equivalent block aliases."
clauses = ["basic.scope.block"]
mode = "run"
result = 42
*/
int main() {
  using F = int;
  using F = int;
  return 42;
}
