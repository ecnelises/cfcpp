/* cf-test
purpose = "Failure to convert to a private base invalidates a simple requirement."
clauses = ["over.best.ics", "expr.prim.req"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
void sink(B *);
template<class T>
concept C = requires(T *p) { sink(p); };
static_assert(!C<D>);
int main() { return 42; }
