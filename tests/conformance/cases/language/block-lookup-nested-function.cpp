/* cf-test
purpose = "Hide a type alias in a nested block with a function."
clauses = ["basic.scope.block"]
mode = "run"
result = 42
*/
int main() {
  using F = int;
  {
    int F(int);
  }
  return 42;
}
