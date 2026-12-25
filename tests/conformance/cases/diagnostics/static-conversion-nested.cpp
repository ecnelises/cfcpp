/* cf-test
purpose = "An inner qualification change requires const on each intervening pointer."
clauses = ["expr.static.cast", "conv.qual"]
mode = "diagnose"
code = "E.cast.static"
*/
const int **f(int **a) {
  return static_cast<const int **>(a); // cf-fail
}
