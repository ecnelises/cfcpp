/* cf-test
purpose = "Recognize the second fixed declarator."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) {
    int a = 0, b = 42;
    return missing(b); // cf-fail
  }
};
int main() { return 42; }
