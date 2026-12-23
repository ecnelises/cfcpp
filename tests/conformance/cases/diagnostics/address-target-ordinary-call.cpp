/* cf-test
purpose = "The expected result of an ordinary call does not deduce a template parameter."
clauses = ["temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template <class T> T f() { return T(42); }
int main() {
  int i = f(); // cf-fail
  return i;
}
