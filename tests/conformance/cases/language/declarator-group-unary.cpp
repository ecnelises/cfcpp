/* cf-test
purpose = "Recognize a unary operator inside the innermost conversion."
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
  C obj(B(A(-42)));
  return -obj.b.a.n;
}
