/* cf-test
purpose = "Preserve the declared type after an attribute."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) {
    [[maybe_unused]] int y = 0;
    return missing(y); // cf-fail
  }
};
int main() { return 42; }
