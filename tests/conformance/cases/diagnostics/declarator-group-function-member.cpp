/* cf-test
purpose = "Reject member access when the declaration interpretation wins."
clauses = ["dcl.ambig.res"]
mode = "diagnose"
code = "E.sema"
*/
struct A {
  int n;
};
struct B {
  A a;
};
struct C {
  B b;
};
int main() {
  int k = 40;
  C obj(B(A(k)));
  return obj.b.a.n; // cf-fail
}
