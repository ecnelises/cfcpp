/* cf-test
purpose = "Use the implicit constexpr status of a defaulted destructor."
clauses = ["dcl.constexpr", "class.dtor"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  ~X() = default;
};
constexpr X v{};
int main() { return 42; }
