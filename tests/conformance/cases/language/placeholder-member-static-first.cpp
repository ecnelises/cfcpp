/* cf-test
purpose = "Declare a non-static member after a static placeholder."
clauses = ["basic.scope.scope", "class.mem.general"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  static inline int _ = 2;
  int _;
};
int main() {
  X x{42};
  auto [n] = x;
  return n;
}
