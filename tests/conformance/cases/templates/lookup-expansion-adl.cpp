/* cf-test
purpose = "Pack expansions remain dependent after all elements have disappeared or have been cast to fixed types."
clauses = ["temp.dep", "temp.dep.expr", "temp.dep.candidate", "temp.variadic"]
mode = "run"
result = 42
*/
namespace N {
struct X {};
constexpr int pick(X, long) { return 1; }
template<class...> constexpr int choose(X, long) { return 1; }
}
template<class... T> constexpr int tail(N::X x, T... values) {
  return pick(x, 0, static_cast<int>(values)...);
}
template<class... T> constexpr int cast(N::X x, T... values) {
  return pick(x, static_cast<int>(values)...);
}
template<class... T> constexpr int fold(N::X x, T... values) {
  return pick(x, (... && static_cast<bool>(values)));
}
template<class... T> constexpr int explicit_pack(N::X x) {
  return choose<T...>(x, 0);
}
namespace N {
constexpr int pick(X, int) { return 42; }
template<class...> constexpr int choose(X, int) { return 42; }
}
static_assert(tail({}) == 42 && cast({}, 0) == 42);
static_assert(fold({}) == 42 && fold({}, 1) == 42);
static_assert(explicit_pack<>({}) == 42);
int main() { return tail({}); }
