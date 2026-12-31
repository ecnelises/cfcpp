/* cf-test
purpose = "Reject excess arguments in the nested initialization."
clauses = ["dcl.ambig.res", "dcl.init.aggr"]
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
  C obj(B(A(1, 2))); // cf-fail
  return obj.b.a.n;
}
