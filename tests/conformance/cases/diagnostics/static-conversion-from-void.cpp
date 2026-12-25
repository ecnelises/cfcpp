/* cf-test
purpose = "Converting a const void pointer to a typed pointer preserves const."
clauses = ["expr.static.cast", "conv.qual"]
mode = "diagnose"
code = "E.cast.static"
*/
int *f(const void *p) {
  return static_cast<int *>(p); // cf-fail
}
