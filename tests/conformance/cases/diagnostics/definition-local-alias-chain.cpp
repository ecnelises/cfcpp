/* cf-test
purpose = "Propagate a fixed cv-qualified alias through a second alias."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  using I = const unsigned long;
  using J = I;
  J x = 42;
  return missing(x); // cf-fail
  return 0;
}
int main() { return 42; }
