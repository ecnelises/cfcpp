/* cf-test
purpose = "A nested lambda cannot read a same-named global in place of a field."
clauses = ["basic.lookup.unqual", "expr.prim.id"]
mode = "diagnose"
code = "E.sema"
*/
int n = 42;
struct A {
  int n;
  struct B {
    int f() {
      return [] {
        return n; // cf-fail
      }();
    }
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
