/* cf-test
purpose = "Treat ambiguous construction in a requirement as unsatisfied."
clauses = ["temp.deduct.funcaddr", "expr.prim.req.simple"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();

struct C {
  int n;
  C(void (*)());
  C(int (*p)(int)) : n(p(41)) {}
};
template<class T>
concept Valid = requires { static_cast<T>(f); };
int main() {
  static_assert(!Valid<C>);
  return 42;
}
