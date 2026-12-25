/* cf-test
purpose = "Array-to-pointer decay cannot hide a lost qualifier."
clauses = ["expr.static.cast", "conv.array"]
mode = "diagnose"
code = "E.cast.static"
*/
int *f(const int (&a)[3]) {
  return static_cast<int *>(a); // cf-fail
}
