/* cf-test
purpose = "Check a fixed loop variable in a range-for body."
clauses = ["temp.dep.expr", "stmt.ranged"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) {
    int b[2] = {};
    for (int i : b)
      return missing(i); // cf-fail
    return 0;
  }
};
int main() { return 42; }
