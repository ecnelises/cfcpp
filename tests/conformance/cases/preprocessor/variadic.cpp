/* cf-test
purpose = "VA_OPT emits its operand only when the variadic arguments contain tokens."
clauses = ["cpp.replace","cpp.subst"]
mode = "constexpr"
*/
#define SUM(x, ...) (x __VA_OPT__(+ (__VA_ARGS__)))
static_assert(SUM(7) == 7);
static_assert(SUM(7, 3) == 10);
