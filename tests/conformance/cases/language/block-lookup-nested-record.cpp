/* cf-test
purpose = "Allow a function to hide a class alias in an enclosing scope."
clauses = ["basic.scope.block"]
mode = "run"
result = 42
*/
struct X {};
int main() {
  using F = X;
  {
    int F(int);
  }
  return 42;
}
