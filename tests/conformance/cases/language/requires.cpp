/* cf-test
purpose = "A false requires-clause removes a function template from overload resolution."
clauses = ["temp.constr"]
mode = "constexpr"
*/
template<class T> requires (sizeof(T) == 1)
constexpr int unit(T x) { return 2; }
constexpr int unit(...) { return 1; }
static_assert(unit('x') == 2);
static_assert(unit(42LL) == 1);
