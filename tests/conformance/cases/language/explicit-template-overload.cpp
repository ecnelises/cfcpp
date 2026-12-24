/* cf-test
purpose = "Prefer a standard conversion when a constructor is explicit."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor"]
mode = "run"
result = 42
*/
struct C {
  int n;
  template <class T> explicit(true) C(T a) : n(a) {}
};
int f(C) { return 1; }
int f(long n) { return n; }
int main() { return f(42); }
