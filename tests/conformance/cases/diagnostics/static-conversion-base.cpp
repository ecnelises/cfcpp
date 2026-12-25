/* cf-test
purpose = "An upcast may not drop volatile from the derived pointee."
clauses = ["expr.static.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.static"
*/
struct A {};
struct D : A {};
A *f(volatile D *d) {
  return static_cast<A *>(d); // cf-fail
}
