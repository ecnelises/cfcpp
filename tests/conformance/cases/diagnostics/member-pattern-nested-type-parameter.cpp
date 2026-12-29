/* cf-test
purpose = "Reject an elaborated name bound to a nested type parameter."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct A {
  template<class S> struct X {
    struct S *p; // cf-fail
  };
};
int main() { return 42; }
