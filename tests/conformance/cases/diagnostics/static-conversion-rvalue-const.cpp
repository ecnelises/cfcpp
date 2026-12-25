/* cf-test
purpose = "An xvalue cannot regain mutability through a static cast."
clauses = ["expr.static.cast", "dcl.init.ref"]
mode = "diagnose"
code = "E.cast.static"
*/
int &&f(const int &&n) {
  return static_cast<int &&>(static_cast<const int &&>(n)); // cf-fail
}
