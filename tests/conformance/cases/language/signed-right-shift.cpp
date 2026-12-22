/* cf-test
purpose = "Signed right shift rounds toward negative infinity."
clauses = ["expr.shift"]
mode = "constexpr"
*/
static_assert((-9 >> 2) == -3);
