/* cf-test
purpose = "A named static cast cannot use the reinterpretation fallback."
clauses = ["expr.cast", "expr.static.cast"]
mode = "diagnose"
code = "E.cast.static"
*/
int main() {
  unsigned x = 42;
  int &r = static_cast<int &>(x); // cf-fail
  return r;
}
