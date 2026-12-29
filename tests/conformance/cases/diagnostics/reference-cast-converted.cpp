/* cf-test
purpose = "Do not manufacture a mutable reference to a converted scalar temporary."
clauses = ["expr.cast"]
mode = "diagnose"
code = "E.type.reference"
*/
int main() {
  double &x = (double &)42; // cf-fail
  return int(x);
}
