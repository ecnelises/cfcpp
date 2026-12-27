/* cf-test
purpose = "A fixed cast target limits ADL to the definition even for a dependent operand, but a dependent target preserves later candidates."
clauses = ["temp.dep.candidate", "temp.dep.expr", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
struct X {};
constexpr int pick(X, long) { return 42; }
}
template<class T> constexpr bool fixed(N::X x, T t) {
  return pick(x, static_cast<int>(t)) == 42 && pick(x, (int)t) == 42 &&
         pick(x, int(t)) == 42 && pick(x, int{t}) == 42 &&
         pick(x, 1 + static_cast<int>(t)) == 42;
}
template<class T> constexpr bool dependent(N::X x) {
  return pick(x, static_cast<T>(0)) == 1 && pick(x, (T)0) == 1 &&
         pick(x, T(0)) == 1 && pick(x, T{0}) == 1;
}
namespace N {
constexpr int pick(X, int) { return 1; }
}
static_assert(fixed({}, 0));
static_assert(dependent<int>({}));
int main() { return fixed({}, 0) && dependent<int>({}) ? 42 : 0; }
