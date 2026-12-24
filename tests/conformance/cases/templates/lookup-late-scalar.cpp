/* cf-test
purpose = "A later namespace function cannot satisfy a dependent call with no associated namespace"
clauses = ["temp.dep.candidate", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> int f(T x) {
  return twice(x); // cf-fail
}
int twice(int x) { return 2 * x; }
int main() { return f(21); }
