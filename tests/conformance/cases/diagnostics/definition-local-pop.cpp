/* cf-test
purpose = "Restore a fixed local after a dependent inner declaration."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T arg) {
  int v = 42;
  {
    T v = arg;
  }
  return unknown(v); // cf-fail
}
int main() { return 42; }
