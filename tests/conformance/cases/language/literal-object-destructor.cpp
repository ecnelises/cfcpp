/* cf-test
purpose = "Accept an explicitly constexpr destructor."
clauses = ["dcl.constexpr", "class.dtor"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  constexpr ~X() {}
};
constexpr X v{};
int main() { return 42; }
