/* cf-test
purpose = "Decompose separate non-static members by position."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int _;
  long _;
};
int main() {
  X x{40, 2};
  auto [a, b] = x;
  return a + b;
}
