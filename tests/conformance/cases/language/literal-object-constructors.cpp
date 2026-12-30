/* cf-test
purpose = "Retain the literal constructor alongside a non-constexpr overload."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  constexpr X() = default;
  X(int);
  X(X &&) {}
};
constexpr X v{};
int main() { return 42; }
