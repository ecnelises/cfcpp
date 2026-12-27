/* cf-test
purpose = "Keep definition-time ADL for a fixed parameter and literal."
clauses = ["temp.dep.candidate", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
struct X {};
constexpr int pick(X, long) { return 42; }
} // namespace N
template <class T> constexpr int test(N::X x) { return pick(x, 1); }
template <class T> constexpr int mixed(N::X x) { return pick(x, 1 + 0); }
template <class T> constexpr int later(N::X x, T t) { return pick(x, 1 + t); }
namespace N {
constexpr int pick(X, int) { return 1; }
} // namespace N
static_assert(test<int>({}) == 42);
static_assert(mixed<int>({}) == 42);
static_assert(later({}, 0) == 1);
int main() { return test<int>({}); }
