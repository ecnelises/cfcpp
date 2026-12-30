/* cf-test
purpose = "Keep private static access invalid inside a dependent requirement."
clauses = ["dcl.spec.auto", "expr.prim.req.simple", "class.access"]
mode = "run"
result = 42
*/
struct Base {};
struct A : Base {
private:
  static int f(int x) { return x + 1; }
};
template<class T>
concept Has = requires(T &t) { t.f; };
static_assert(!Has<A>);
int main() { return 42; }
