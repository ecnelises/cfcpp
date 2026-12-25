/* cf-test
purpose = "Keep circular expansion disabled through a second replacement inside a macro argument."
clauses = ["cpp.rescan"]
mode = "constexpr"
*/
constexpr int value = 42;
#define ID(x) x
#define value ID(next)
#define next value
static_assert(value == 42);
