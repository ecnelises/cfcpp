/* cf-test
purpose = "A suppressed object macro stays unavailable when its prescanned argument is substituted."
clauses = ["cpp.rescan", "cpp.subst"]
mode = "constexpr"
*/
constexpr int number = 41;
#define number number + 1
#define PASS(expr) expr
static_assert(PASS(number) == 42);
static_assert(PASS(PASS(number)) == 42);
