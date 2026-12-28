/* cf-test
purpose = "A mismatched destructor specialization fails a simple requirement."
clauses = ["expr.prim.id.dtor", "expr.prim.req", "temp.constr"]
mode = "run"
result = 42
*/
template<class T> struct Cell {};
template<class T, class A>
concept Destroy = requires(T &x) { x.~Cell<A>(); };
static_assert(Destroy<Cell<int>, int>);
static_assert(!Destroy<Cell<int>, long>);
static_assert(!Destroy<int, int>);
int main() { return 42; }
