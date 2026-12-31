/* cf-test
purpose = "Recognize a local deduced from an integer literal."
clauses = ["temp.res", "dcl.spec.auto"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  auto v = 42;
  return unknown(v); // cf-fail
}
int main() { return 42; }
