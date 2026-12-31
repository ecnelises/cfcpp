/* cf-test
purpose = "Check a fixed argument in a member template."
clauses = ["temp.dep.expr", "temp.mem"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  template<class U> int f(U x) {
    int a = 42;
    return missing(a); // cf-fail
  }
};
int main() { return 42; }
