/* cf-test
purpose = "Keep a conversion to distinct base subobjects out of a satisfied requirement."
clauses = ["over.best.ics", "expr.prim.req"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct L : B {};
struct R : B {};
struct D : L, R {};
void sink(B *);
template<class T>
concept C = requires(T *p) { sink(p); };
static_assert(!C<D>);
int main() { return 42; }
