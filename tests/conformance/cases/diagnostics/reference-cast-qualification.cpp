/* cf-test
purpose = "A named const cast cannot change an arithmetic type."
clauses = ["expr.cast", "expr.const.cast"]
mode = "diagnose"
code = "E.cast.const"
*/
int main() {
  unsigned x = 42;
  int &r = const_cast<int &>(x); // cf-fail
  return r;
}
