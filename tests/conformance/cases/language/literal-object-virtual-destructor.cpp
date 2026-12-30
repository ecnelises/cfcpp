/* cf-test
purpose = "Accept a constexpr virtual destructor."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  virtual constexpr ~X() {}
};
constexpr X v{};
int main() { return 42; }
