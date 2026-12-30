/* cf-test
purpose = "Resolve the callback after substituting the outer function argument."
clauses = ["temp.deduct.funcaddr", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> T f(T x) { return x + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
template<class T> int g(C c, T y = 1) { return c.n; }
int main() { return g<int>(f); }
