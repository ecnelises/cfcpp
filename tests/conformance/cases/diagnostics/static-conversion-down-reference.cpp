/* cf-test
purpose = "A static downcast to a derived reference preserves cv."
clauses = ["expr.static.cast", "dcl.init.ref"]
mode = "diagnose"
code = "E.cast.static"
*/
struct A {};
struct D : A {};
D &&f(const A &a) {
  return static_cast<D &&>(a); // cf-fail
}
