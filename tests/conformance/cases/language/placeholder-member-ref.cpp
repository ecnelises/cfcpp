/* cf-test
purpose = "Select the correct reference member during decomposition."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int &_;
  int &_;
};
int main() {
  int m = 6, n = 7;
  X x{m, n};
  auto [a, b] = x;
  return a * b;
}
