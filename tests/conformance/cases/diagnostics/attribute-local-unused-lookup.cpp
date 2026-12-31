/* cf-test
purpose = "Check fixed initializer names even in an unused function template."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T arg) {
  [[maybe_unused]] T n = missing; // cf-fail
  return n;
}
int main() { return 42; }
