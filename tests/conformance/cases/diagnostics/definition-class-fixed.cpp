/* cf-test
purpose = "Require a declaration for a call with an integer initialized from T."
clauses = ["temp.dep.expr", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T t, int p = 0) {
    int n = t;
    return unknown(n); // cf-fail
  }
};
int main() { return 42; }
