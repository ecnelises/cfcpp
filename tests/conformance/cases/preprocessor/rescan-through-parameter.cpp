/* cf-test
purpose = "Preserve active outer macros while prescanning an argument of a nested call."
clauses = ["cpp.rescan", "cpp.subst"]
mode = "constexpr"
*/
constexpr int evaluate(int n) { return n; }
#define CALL(f, x) f(x)
#define WRAP(x) x
#define evaluate(x) WRAP(evaluate(x))
static_assert(evaluate(42) == 42);
static_assert(CALL(evaluate, 42) == 42);
