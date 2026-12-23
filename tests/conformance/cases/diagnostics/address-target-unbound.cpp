/* cf-test
purpose = "A placeholder return type cannot itself deduce a template argument."
clauses = ["temp.deduct.funcaddr"]
mode = "diagnose"
code = "E.overload.address"
*/
template <class T> auto g() { return T(42); }
int main() {
  int (*p)() = g; // cf-fail
  return p();
}
