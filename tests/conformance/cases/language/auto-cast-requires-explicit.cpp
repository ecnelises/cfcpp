/* cf-test
purpose = "Accept an explicit copy in a simple requirement."
clauses = ["expr.type.conv", "dcl.type.auto.deduct", "expr.prim.req"]
mode = "run"
result = 42
years = [23, 26]
*/
struct C {
  C() {}
  explicit C(const C &) {}
};
template <class T>
concept Good = requires(T &x) { auto(x); };
static_assert(Good<C>);
int main() { return 42; }
