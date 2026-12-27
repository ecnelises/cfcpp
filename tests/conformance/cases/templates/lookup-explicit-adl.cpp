/* cf-test
purpose = "Only a dependent template-id or argument reopens argument-dependent lookup for an unqualified explicit specialization call."
clauses = ["temp.dep.candidate", "temp.dep", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
struct X {};
template<class> constexpr int pick(X, long) { return 42; }
}
template<class T> constexpr int fixed(N::X x) { return pick<int>(x, 0); }
template<class T> constexpr int dependent(N::X x) { return pick<T>(x, 0); }
namespace N {
template<class> constexpr int pick(X, int) { return 1; }
}
static_assert(fixed<int>({}) == 42);
static_assert(dependent<int>({}) == 1);
int main() { return fixed<int>({}); }
