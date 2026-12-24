/* cf-test
purpose = "Reject an implicit argument conversion using an explicit conversion function."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
struct C {
  template <class T> explicit operator T() const { return 42; }
};
int f(int n) { return n; }
int main() { return f(C{}); } // cf-fail
