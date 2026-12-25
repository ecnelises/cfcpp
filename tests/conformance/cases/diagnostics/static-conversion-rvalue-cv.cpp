/* cf-test
purpose = "Changing value category by static cast cannot drop volatile."
clauses = ["expr.static.cast", "dcl.init.ref"]
mode = "diagnose"
code = "E.cast.static"
*/
int &&f(volatile int &a) {
  return static_cast<int &&>(a); // cf-fail
}
