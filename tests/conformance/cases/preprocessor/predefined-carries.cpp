/* cf-test
purpose = "Report carries_dependency up to C++23."
clauses = ["cpp.cond"]
mode = "constexpr"
years = [20, 23]
*/
#if __has_cpp_attribute(carries_dependency) != 200809L
#error Missing attribute
#endif
static_assert(true);
