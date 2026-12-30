/* cf-test
purpose = "Check access to a constexpr constructor separately."
clauses = ["basic.types"]
mode = "diagnose"
code = "E.member.access"
*/
struct X {
  int n;

private:
  constexpr X() : n(42) {}
};
constexpr X v{}; // cf-fail
int main() { return 42; }
