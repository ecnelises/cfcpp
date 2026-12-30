/* cf-test
purpose = "Reject a non-constexpr virtual destructor."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n = 42;
  virtual ~X() {}
};
constexpr X v{}; // cf-fail
int main() { return 42; }
