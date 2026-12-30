/* cf-test
purpose = "Consider constrained callback specializations."
clauses = ["temp.deduct.funcaddr", "over.over"]
mode = "run"
result = 42
*/
template<class T> T f(T x) { return x + 1; }
template<class T>
  requires(sizeof(T) == 4)
T f(T n) {
  return n + 1;
}
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); }
