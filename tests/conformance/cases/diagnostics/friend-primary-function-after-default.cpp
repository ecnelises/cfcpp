/* cf-test
purpose = "Reject a reachable declaration after a friend with a default template argument."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class T = int> friend int f(X, T) { return 42; }
};
template<class T> int f(X, T); // cf-fail
int main() { return f(X{}, 0); }
