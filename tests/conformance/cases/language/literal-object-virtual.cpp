/* cf-test
purpose = "Allow a constexpr virtual method on an otherwise literal class."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  virtual constexpr int value() { return n; }
};
constexpr X v{};
int main() { return 42; }
