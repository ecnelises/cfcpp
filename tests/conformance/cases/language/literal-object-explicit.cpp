/* cf-test
purpose = "Allow direct list construction with a defaulted explicit constructor."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  explicit constexpr X() = default;
};
constexpr X v{};
int main() { return 42; }
