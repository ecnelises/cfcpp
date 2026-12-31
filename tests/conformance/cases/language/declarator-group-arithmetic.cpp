/* cf-test
purpose = "Distinguish a local variable in an arithmetic expression from a type name."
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
  int k = 40;
  C obj(B(A(k + 2)));
  return obj.b.a.n;
}
