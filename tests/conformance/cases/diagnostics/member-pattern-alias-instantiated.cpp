/* cf-test
purpose = "Reject the alias even when its substitution is a class with the same spelling."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct X {
  using S = T;
  struct S *p; // cf-fail
};
struct S {};
X<S> x;
int main() { return 42; }
