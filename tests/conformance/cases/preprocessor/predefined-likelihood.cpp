/* cf-test
purpose = "Permit function-like macros using branch prediction attribute names."
clauses = ["macro.names", "cpp.replace"]
mode = "constexpr"
*/
#define likely(x) ((x) != 0)
#define unlikely(x) ((x) == 0)
static_assert(likely(42) && unlikely(0));
#undef likely
#undef unlikely
#if defined(likely) || defined(unlikely)
#error A function-like macro was retained
#endif
