/* cf-test
purpose = "Use a template default when a callback set contains a template."
clauses = ["temp.deduct.call", "class.conv.ctor"]
mode = "run"
result = 42
*/
template<class T> T f(T x) { return x + 1; }
void f();
struct C {
  int n;
  template<class T = int> C(T (*p)(T)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); }
