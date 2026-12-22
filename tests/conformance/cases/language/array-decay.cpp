/* cf-test
purpose = "Array-to-pointer conversion is suppressed on the operand of sizeof."
clauses = ["conv.array","expr.sizeof"]
mode = "constexpr"
*/
constexpr int xs[] = {2, 4, 8, 16};
static_assert(sizeof(xs) / sizeof(*xs) == 4);
