/* cf-test
purpose = "Reject an alias of the corresponding namespace class."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
struct S {};
template<class T> struct X {
  using S = ::S;
  struct S *p; // cf-fail
};
int main() { return 42; }
