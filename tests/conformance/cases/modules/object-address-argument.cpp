/* cf-test
purpose = "Use a reachable one-past pointer as a constant template argument and read the final element."
clauses = ["module.reach", "temp.arg.nontype", "expr.const"]
mode = "constexpr"
units = ["units/addresses.cppm"]
*/
import addresses;
template<const int *P> struct Last { static constexpr int value = P[-1]; };
static_assert(Last<past>::value == 30);
