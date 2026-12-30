/* cf-test
purpose = "Permit an assignment to the object during constexpr destruction."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  constexpr ~X() { n = 0; }
};
constexpr X v{};
int main() { return 42; }
