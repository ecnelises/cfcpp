/* cf-test
purpose = "Unrelated object pointers need a different cast."
clauses = ["expr.static.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.static"
*/
int *f(short *a) {
  return static_cast<int *>(a); // cf-fail
}
