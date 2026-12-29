/* cf-test
purpose = "A type template parameter cannot be named by an elaborated type."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class S> struct X {
  struct S *p; // cf-fail
};
int main() { return 42; }
