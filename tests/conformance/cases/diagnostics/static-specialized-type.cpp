/* cf-test
purpose = "Reject a member type as a data specialization target."
clauses = ["temp.expl.spec", "dcl.typedef"]
mode = "diagnose"
code = "E.template.specialization"
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  using n = int;
};
using X = A<int>;
template<> int X::n = 42; // cf-fail
int main() { return 42; }
