/* cf-test
purpose = "Reject deduction of a constructor parameter from an unresolved set containing a function template."
clauses = ["temp.deduct.funcaddr", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> T f(T x) { return x + 1; }
void f();
struct C {
  int n;
  template<class T> C(T (*p)(T)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); } // cf-fail
