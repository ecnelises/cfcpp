/* cf-test
purpose = "Deduce a converting constructor template for an overloaded callback."
clauses = ["temp.deduct.call", "class.conv.ctor"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();

struct C {
  int n;
  template<class T> C(T (*p)(T)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); }
