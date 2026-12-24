/* cf-test
purpose = "Report the C++23 assume attribute after macro expansion."
clauses = ["cpp.cond"]
mode = "constexpr"
years = [23, 26]
*/
#define A assume
#if __has_cpp_attribute(A) != 202207L
#error Missing assume
#endif
static_assert(true);
