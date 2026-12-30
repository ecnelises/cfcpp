/* cf-test
purpose = "Reject copy-list-initialization of a nonliteral constexpr object."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  constexpr X() = default;
  ~X() {}
};
constexpr X v = {}; // cf-fail
int main() { return 42; }
