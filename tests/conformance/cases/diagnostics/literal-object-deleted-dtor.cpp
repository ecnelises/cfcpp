/* cf-test
purpose = "Reject storage for an object with a deleted destructor."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct X {
  int n = 42;
  ~X() = delete;
};
constexpr X v{}; // cf-fail
int main() { return 42; }
