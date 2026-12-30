/* cf-test
purpose = "Accept an array of literal elements."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  int n[1] = {42};
};
constexpr X v{};
int main() { return 42; }
