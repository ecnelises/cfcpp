/* cf-test
purpose = "Inspect a function call inside two functional conversions."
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
int fn(int n) { return n; }
int main() {
  C obj(B(A(fn(42))));
  return obj.b.a.n;
}
