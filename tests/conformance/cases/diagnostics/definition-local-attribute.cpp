/* cf-test
purpose = "Track a fixed declaration after an attribute."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  [[maybe_unused]] int v = arg;
  return unknown(v); // cf-fail
}
int main() { return 42; }
