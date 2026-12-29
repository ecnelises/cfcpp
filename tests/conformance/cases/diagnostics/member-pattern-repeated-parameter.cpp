/* cf-test
purpose = "Reject a repeated definition with a class-key added to a parameter."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct S {
  int n;
};
template<class T> int f(struct S, T) { return 1; }
template<class T> int f(S, T) { return 2; } // cf-fail
int main() { return 42; }
