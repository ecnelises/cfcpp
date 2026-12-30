/* cf-test
purpose = "Reject data member access on a function declared through an inherited alias."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "diagnose"
code = "E.sema"
*/
struct X {
  using Type = int;
};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Y<int>::Type());
  return y.n; // cf-fail
}
