/* cf-test
purpose = "A named reinterpret cast cannot remove const."
clauses = ["expr.cast", "expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int main() {
  int a = 42;
  const int &x = a;
  int &r = reinterpret_cast<int &>(x); // cf-fail
  return r;
}
