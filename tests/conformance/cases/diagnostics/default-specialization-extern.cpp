/* cf-test
purpose = "Reject a non-defining extern declaration with constexpr."
clauses = ["temp.decls", "dcl.constexpr"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  int n = 42;
};
template<class T> extern constexpr X x; // cf-fail
int main() { return 42; }
