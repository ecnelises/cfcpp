/* cf-test
purpose = "Reject a constrained static function when the constraint is unsatisfied."
clauses = ["dcl.spec.auto", "temp.constr.constr"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct A {
  static int f(int n)
    requires(false)
  {
    return n;
  }
};
int main() {
  auto cb = A<int>{}.f; // cf-fail
  return cb(42);
}
