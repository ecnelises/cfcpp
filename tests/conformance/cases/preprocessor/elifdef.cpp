/* cf-test
purpose = "An elifdef directive tests whether its identifier is defined after a false branch."
clauses = ["cpp.cond"]
mode = "constexpr"
years = [23,26]
*/
#define SELECT
#if 0
#error skipped
#elifdef SELECT
constexpr int n = 42;
#else
#error unreachable
#endif
static_assert(n == 42);
