/* cf-test
purpose = "Recognize a provided constexpr default constructor."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr X(int n = 42) : n(n) {}
};
constexpr X v{};
int main() { return 42; }
