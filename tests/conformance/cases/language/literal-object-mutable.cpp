/* cf-test
purpose = "Allow a mutable member in a literal class."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  mutable int n = 42;
};
constexpr X v{};
int main() { return 42; }
