/* cf-test
purpose = "Conversion to void pointer preserves the pointee's qualifiers."
clauses = ["expr.static.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.static"
*/
void *f(const int *p) {
  return static_cast<void *>(p); // cf-fail
}
