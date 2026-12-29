/* cf-test
purpose = "Check an inherited alias before introducing a namespace tag."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
struct S {
  int n;
};
struct Base {
  using S = ::S;
};
template<class T> struct X : Base {
  struct S *p; // cf-fail
};
int main() { return 42; }
