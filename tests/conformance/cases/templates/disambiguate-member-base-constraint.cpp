/* cf-test
purpose = "Treat a non-template base member as an unmet template-id requirement."
clauses = ["temp.names", "expr.ref", "expr.prim.req"]
mode = "run"
result = 42
*/
struct B {
  int f(int n) { return n; }
};
struct D : B {};
template<class T>
concept Valid = requires(T x) { x.B::template f<int>(10); };
static_assert(!Valid<D>);
int main() { return 42; }
