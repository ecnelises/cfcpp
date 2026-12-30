/* cf-test
purpose = "Allow a private field in a literal class."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
private:
  int n = 42;
};
constexpr X v{};
int main() { return 42; }
