/* cf-test
purpose = "Reject a reachable redeclaration after a defining friend with a default argument."
clauses = ["temp.param", "dcl.fct.default"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class T> friend int f(X, T = 1) { return 42; }
};
template<class T> int f(X, T); // cf-fail
int main() { return f(X{}, 2); }
