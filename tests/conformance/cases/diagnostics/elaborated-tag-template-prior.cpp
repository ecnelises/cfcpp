/* cf-test
purpose = "Diagnose the wrong key for an existing class in an unused template."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
struct S {};
template<class T> struct X {
  union S *p; // cf-fail
};
int main() { return 42; }
