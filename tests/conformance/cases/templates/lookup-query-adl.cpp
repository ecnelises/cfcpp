/* cf-test
purpose = "The types of unevaluated queries, ordinary literals and fixed braced arguments do not depend on the substituted template values."
clauses = ["temp.dep.candidate", "temp.dep.expr", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
struct X {};
constexpr int pick(X, long) { return 42; }
constexpr int pointer(X, const char *) { return 42; }
}
template<class T> constexpr bool test(N::X x, T t) {
  return pick(x, sizeof(T)) == 42 && pick(x, alignof(T)) == 42 &&
         pick(x, noexcept(t)) == 42 && pick(x, requires { t + 1; }) == 42 &&
         pick(x, true) == 42 && pick(x, 'a') == 42 &&
         pick(x, 1.0) == 42 && pick(x, {1}) == 42 &&
         pointer(x, nullptr) == 42;
}
namespace N {
template<class T> constexpr int pick(X, T) { return 1; }
constexpr int pick(X, int) { return 1; }
constexpr int pointer(X, decltype(nullptr)) { return 1; }
}
static_assert(test({}, 0));
int main() { return test({}, 0) ? 42 : 1; }
