/* cf-test
purpose = "A static cast cannot bind a mutable lvalue reference to a prvalue."
clauses = ["expr.static.cast", "dcl.init.ref"]
mode = "diagnose"
code = "E.cast.static"
*/
int &f(int x) {
  return static_cast<int &>(x + 1); // cf-fail
}
