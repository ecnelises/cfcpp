/* cf-test
purpose = "Reject an implicit argument conversion using an explicit constructor."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor"]
mode = "diagnose"
code = "E.overload.none"
*/
struct C {
  template <class T> explicit C(T) {}
};
int f(C) { return 1; }
int main() { return f(42); } // cf-fail
