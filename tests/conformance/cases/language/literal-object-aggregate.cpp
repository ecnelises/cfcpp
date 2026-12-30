/* cf-test
purpose = "Form a literal aggregate with default member initialization."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
constexpr X v{};
int main() { return 42; }
