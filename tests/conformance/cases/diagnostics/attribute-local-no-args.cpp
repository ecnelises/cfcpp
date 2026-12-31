/* cf-test
purpose = "A non-dependent call in an initializer cannot see a later declaration."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T arg) {
  [[maybe_unused]] T n = missing(); // cf-fail
  return n;
}
int missing() { return 42; }
int main() { return f(42); }
