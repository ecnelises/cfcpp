/* cf-test
purpose = "Reject an extern storage-class specifier on an explicit specialization."
clauses = ["temp.expl.spec", "dcl.stc"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> extern int X::n; // cf-fail
int main() { return 42; }
