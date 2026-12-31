/* cf-test
purpose = "Hide a dependent argument with a fixed local."
clauses = ["temp.dep.expr", "basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T t, int p = 0) {
    T n = t;
    {
      int n = 42;
      return unknown(n); // cf-fail
    }
  }
};
int main() { return 42; }
