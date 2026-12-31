/* cf-test
purpose = "Select an initializer from a nested braced conversion."
clauses = ["dcl.ambig.res", "dcl.init.aggr"]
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
  C obj(B(A{42}));
  return obj.b.a.n;
}
