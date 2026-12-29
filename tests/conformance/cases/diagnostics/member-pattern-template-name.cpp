/* cf-test
purpose = "Require arguments when a class template is used as an elaborated type."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class> struct A {};
template<class T> struct X {
  struct A *p; // cf-fail
};
int main() { return 42; }
