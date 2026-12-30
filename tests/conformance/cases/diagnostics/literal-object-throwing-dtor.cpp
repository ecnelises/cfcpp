/* cf-test
purpose = "Reject a user-provided runtime destructor with an explicit exception specification."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  ~X() noexcept(false) {}
};
constexpr X v{}; // cf-fail
int main() { return 42; }
