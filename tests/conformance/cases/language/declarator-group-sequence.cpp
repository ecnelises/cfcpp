/* cf-test
purpose = "Respect parentheses around a comma expression."
clauses = ["dcl.ambig.res", "expr.comma"]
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
  C obj(B(A((0, 42))));
  return obj.b.a.n;
}
