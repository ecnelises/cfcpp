/* cf-test
purpose = "Two different deductions from a parameter and a return type conflict."
clauses = ["temp.deduct.funcaddr"]
mode = "diagnose"
code = "E.overload.address"
*/
template <class T> T f(T x) { return x; }
int main() {
  int (*p)(long) = f; // cf-fail
  return p(42);
}
