/* cf-test
purpose = "Hide a block function with an inner type alias."
clauses = ["basic.scope.block"]
mode = "run"
result = 42
*/
int main() {
  int F(int);
  {
    using F = void;
  }
  return 42;
}
