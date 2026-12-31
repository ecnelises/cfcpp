/* cf-test
purpose = "Recognize a fixed parameter with a default argument."
clauses = ["temp.dep.expr", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T t, int n = 0) { return unknown(n); } // cf-fail
};
int main() { return 42; }
