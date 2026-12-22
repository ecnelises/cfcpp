/* cf-test
purpose = "A captureless generic lambda can initialize a compatible function pointer."
clauses = ["expr.prim.lambda.closure","expr.call"]
mode = "constexpr"
*/
constexpr int (*twice)(int) = [](auto n) { return n + n; };
static_assert(twice(2) == 4);
