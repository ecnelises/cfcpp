/* cf-test
purpose = "Reject a value use of the outer field from the inner method."
clauses = ["expr.prim.id"]
mode = "diagnose"
code = "E.sema"
*/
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
