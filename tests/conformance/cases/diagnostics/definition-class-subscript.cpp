/* cf-test
purpose = "Check a fixed element in a local array."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) {
    int v[2]{};
    return missing(v[1]); // cf-fail
  }
};
int main() { return 42; }
