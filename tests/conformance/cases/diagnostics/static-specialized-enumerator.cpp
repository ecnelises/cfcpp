/* cf-test
purpose = "Reject an enumerator used as a data specialization."
clauses = ["temp.expl.spec", "dcl.enum"]
mode = "diagnose"
code = "E.template.specialization"
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  enum { n = 42 };
};
using X = A<int>;
template<> int X::n = 42; // cf-fail
int main() { return 42; }
