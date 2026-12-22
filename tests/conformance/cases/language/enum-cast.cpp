/* cf-test
purpose = "A scoped enumeration with fixed underlying type can be explicitly converted to an integer."
clauses = ["expr.cast","conv.integral"]
mode = "constexpr"
*/
enum class Unit : unsigned short { answer = 42 };
static_assert(static_cast<int>(Unit::answer) == 42);
