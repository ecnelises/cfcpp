/* cf-test
purpose = "Admit a constructor with explicit false in a function call."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor"]
mode = "run"
result = 42
*/
struct C {
  int x;
  template <class T> explicit(false) C(T i) : x(i) {}
};
int f(C c) { return c.x; }
int main() { return f(42); }
