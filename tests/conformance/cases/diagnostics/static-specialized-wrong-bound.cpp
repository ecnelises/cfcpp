/* cf-test
purpose = "Require compatible array bounds."
clauses = ["temp.expl.spec", "dcl.array"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  static int n[4];
};
using X = A<int>;
template<> int X::n[2] = {20, 22}; // cf-fail
int main() { return 42; }
