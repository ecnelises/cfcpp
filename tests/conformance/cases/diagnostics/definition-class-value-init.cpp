/* cf-test
purpose = "Recognize a value-initialized fundamental type."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) { return missing(int{}); } // cf-fail
};
int main() { return 42; }
