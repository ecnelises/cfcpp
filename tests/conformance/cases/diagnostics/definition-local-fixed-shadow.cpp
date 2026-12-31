/* cf-test
purpose = "Let an inner scalar hide a dependent parameter."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T v) {
  {
    int v = 42;
    return unknown(v); // cf-fail
  }
}
int main() { return 42; }
