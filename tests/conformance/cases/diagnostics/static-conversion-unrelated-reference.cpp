/* cf-test
purpose = "Static conversion between unrelated references cannot reinterpret an object."
clauses = ["expr.static.cast", "dcl.init.ref"]
mode = "diagnose"
code = "E.cast.static"
*/
int &f(long &n) {
  return static_cast<int &>(n); // cf-fail
}
