/* cf-test
purpose = "Adjusting an lvalue to a base reference preserves cv."
clauses = ["expr.static.cast", "dcl.init.ref"]
mode = "diagnose"
code = "E.cast.static"
*/
struct A {};
struct D : A {};
A &f(volatile D &d) {
  return static_cast<A &>(d); // cf-fail
}
