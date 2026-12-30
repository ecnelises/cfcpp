/* cf-test
purpose = "Reject a converting constructor with no unique callback deduction."
clauses = ["temp.deduct.call", "class.conv.ctor"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
void f();
char f(char);
struct C {
  int n;
  template<class T> C(T (*p)(T)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); } // cf-fail
