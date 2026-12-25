/* cf-test
purpose = "A static cast cannot reinterpret nullptr as a pointer-sized integer."
clauses = ["expr.static.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.static"
*/
long f() {
  return static_cast<long>(nullptr); // cf-fail
}
