/* cf-test
purpose = "Copy all subobjects even with repeated names."
clauses = ["basic.scope.scope", "class.copy.ctor"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int _;
  int _;
};
int main() {
  X x{6, 7};
  X y = x;
  auto [a, b] = y;
  return a * b;
}
