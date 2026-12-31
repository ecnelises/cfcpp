/* cf-test
purpose = "Check a local pointer to a fundamental type."
clauses = ["temp.dep.expr", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T t, int p = 0) {
    int *n = nullptr;
    return unknown(n); // cf-fail
  }
};
int main() { return 42; }
