/* cf-test
purpose = "Evaluate distinct default member initializers."
clauses = ["basic.scope.scope", "class.base.init"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int _ = 6;
  int _ = 7;
  X() {}
};
int main() {
  X x;
  auto [a, b] = x;
  return a * b;
}
