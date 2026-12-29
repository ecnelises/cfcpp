/* cf-test
purpose = "Distinguish a member body from a class body after an elaborated result type."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> struct A {
  struct B *f() {
    struct C *p;
    return 0;
  }
};
C *q; // cf-fail
int main() { return 42; }
