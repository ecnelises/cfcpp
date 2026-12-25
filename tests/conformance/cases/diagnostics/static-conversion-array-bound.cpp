/* cf-test
purpose = "The inverse of array bound removal is not a static pointer conversion."
clauses = ["expr.static.cast", "conv.qual"]
mode = "diagnose"
code = "E.cast.static"
*/
using A = int[];
using B = int[3];
B *f(A *a) {
  return static_cast<B *>(a); // cf-fail
}
