/* cf-test
purpose = "Use an explicit template argument for a callback."
clauses = ["temp.deduct.funcaddr", "over.over"]
mode = "run"
result = 42
*/
template<class T> T f(T x) { return x + 1; }
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f<int>); }
