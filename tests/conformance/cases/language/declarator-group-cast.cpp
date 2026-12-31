/* cf-test
purpose = "Recognize a numeric operand following a parenthesized cast type."
clauses = ["dcl.ambig.res", "expr.cast"]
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
  C obj(B(A((int)42)));
  return obj.b.a.n;
}
