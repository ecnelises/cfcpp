/* cf-test
purpose = "A scoped enumeration cannot supply an arbitrary pointer value."
clauses = ["expr.static.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.static"
*/
enum class E {
  a
};
int *f() {
  return static_cast<int *>(E::a); // cf-fail
}
