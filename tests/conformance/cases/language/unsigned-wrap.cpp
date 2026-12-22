/* cf-test
purpose = "Unsigned arithmetic is performed modulo two to the width of the type."
clauses = ["basic.fundamental"]
mode = "constexpr"
*/
constexpr unsigned n = 0u - 1u;
static_assert(n > 0u && n + 1u == 0u);
