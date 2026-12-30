/* cf-test
purpose = "Deduce a constructor template parameter from the callback result alone."
clauses = ["temp.deduct.call", "class.conv.ctor"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();

struct C {
  int n;
  template<class T> C(T (*p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&f); }
