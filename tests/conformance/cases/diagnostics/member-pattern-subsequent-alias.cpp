/* cf-test
purpose = "Do not reuse a prior typedef-name as an elaborated class name."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct X {
  typedef struct S S;
  struct S *p; // cf-fail
};
struct S {
  int n;
};
int main() { return 42; }
