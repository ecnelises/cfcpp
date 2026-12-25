/* cf-test
purpose = "Use constinit with const integral and enumeration objects as constant expressions."
clauses = ["dcl.constinit", "expr.const"]
mode = "constexpr"
*/
enum class Mode : int { last = 2 };
constinit const Mode m = Mode::last;
constinit const int value = 40;
static_assert(value + int(m) == 42);
