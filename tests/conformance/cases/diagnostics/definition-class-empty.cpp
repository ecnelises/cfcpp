/* cf-test
purpose = "Check an empty argument list in a member body."
clauses = ["temp.dep.expr", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T t, int p = 0) { return unknown(); } // cf-fail
};
int main() { return 42; }
