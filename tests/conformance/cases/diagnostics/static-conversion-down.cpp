/* cf-test
purpose = "An inverse base conversion may not remove const from the base pointee."
clauses = ["expr.static.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.static"
*/
struct A {};
struct D : A {};
D *f(const A *a) {
  return static_cast<D *>(a); // cf-fail
}
