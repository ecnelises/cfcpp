/* cf-test
purpose = "Require consistent deduction from all parts of a function reference target."
clauses = ["over.over"]
mode = "diagnose"
code = "E.overload.address"
*/
template<class T> T f(T a) {
  return a;
}
int main() {
  int (&r)(long) = f; // cf-fail
  return 42;
}
