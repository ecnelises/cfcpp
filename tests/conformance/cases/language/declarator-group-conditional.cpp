/* cf-test
purpose = "Use a conditional expression to initialize the nested aggregate."
clauses = ["dcl.ambig.res"]
mode = "run"
result = 42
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
  C obj(B(A(true ? 42 : 0)));
  return obj.b.a.n;
}
