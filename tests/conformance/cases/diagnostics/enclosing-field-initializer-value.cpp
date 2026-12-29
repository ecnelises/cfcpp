/* cf-test
purpose = "A default member initializer cannot read the enclosing field without an object."
clauses = ["basic.lookup.unqual", "expr.prim.id"]
mode = "diagnose"
code = "E.sema"
*/
int n = 42;
struct A {
  int n;
  struct B {
    int x = n; // cf-fail
  };
};
int main() {
  using X = A::B;
  return X{}.x;
}
