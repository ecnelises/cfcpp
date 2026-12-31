/* cf-test
purpose = "Use the result of a lambda call inside a conversion."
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
  C obj(B(A([] { return 42; }())));
  return obj.b.a.n;
}
