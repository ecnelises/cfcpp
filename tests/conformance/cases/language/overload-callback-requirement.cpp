/* cf-test
purpose = "Satisfy a requirement containing direct conversion of an overloaded function."
clauses = ["temp.deduct.funcaddr", "expr.prim.req.simple"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();

struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
template<class T>
concept Valid = requires { static_cast<T>(f); };
int main() {
  static_assert(Valid<C>);
  return g(f);
}
