/* cf-test
purpose = "Check a placeholder initialized from an integer."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T t) {
    auto n = 1;
    return unknown(n); // cf-fail
  }
};
int main() { return 42; }
