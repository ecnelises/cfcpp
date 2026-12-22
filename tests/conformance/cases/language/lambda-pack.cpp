/* cf-test
purpose = "A generic lambda parameter pack accepts zero or more arguments."
clauses = ["expr.prim.lambda.closure","temp.variadic"]
mode = "constexpr"
*/
constexpr auto total = [](auto... xs) { return (0 + ... + xs); };
static_assert(total() == 0);
static_assert(total(13, 29) == 42);
