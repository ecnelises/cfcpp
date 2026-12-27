/* cf-test
purpose = "A value-dependent constant argument can have fixed type. A cast of one occurrence does not affect the next use."
clauses = ["temp.dep.expr", "temp.dep.constexpr", "temp.dep.candidate", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
struct X {};
constexpr int pick(X, long) { return 42; }
}
template<int V> constexpr int fixed(N::X x) { return pick(x, V); }
template<class T, T V> constexpr int dependent(N::X x) { return pick(x, V); }
template<auto V> constexpr int repeated(N::X x) {
  return pick(x, static_cast<int>(V)) == 42 ? pick(x, V) : 0;
}
namespace N {
constexpr int pick(X, int) { return 1; }
}
static_assert(fixed<0>({}) == 42);
static_assert(dependent<int, 0>({}) == 1);
static_assert(repeated<0>({}) == 1);
int main() { return fixed<0>({}); }
