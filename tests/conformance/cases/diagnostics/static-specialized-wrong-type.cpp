/* cf-test
purpose = "Reject a specialization with an incompatible type."
clauses = ["temp.expl.spec", "class.static.data"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  static int n;
};
using X = A<int>;
template<> short X::n = 42; // cf-fail
int main() { return 42; }
