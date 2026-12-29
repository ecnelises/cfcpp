/* cf-test
purpose = "An outer field cannot fall through to an evaluated namespace variable."
clauses = ["basic.lookup.unqual", "expr.prim.id"]
mode = "diagnose"
code = "E.sema"
*/
int n = 42;
struct A {
  int n;
  struct B {
    int f() {
      return n; // cf-fail
    }
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
