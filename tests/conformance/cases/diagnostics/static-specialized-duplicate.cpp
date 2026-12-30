/* cf-test
purpose = "Reject multiple initialized definitions of the same specialization."
clauses = ["temp.expl.spec", "basic.def.odr"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> int X::n = 42;
template<> int A<int>::n = 42; // cf-fail
int main() { return X::n; }
