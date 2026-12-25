/* cf-test
purpose = "A static lvalue reference cast cannot remove const."
clauses = ["expr.static.cast", "dcl.init.ref"]
mode = "diagnose"
code = "E.cast.static"
*/
int &f(const int &a) {
  return static_cast<int &>(a); // cf-fail
}
