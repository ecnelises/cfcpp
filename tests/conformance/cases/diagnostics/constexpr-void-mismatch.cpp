/* cf-test
purpose = "An object and its first member have the same address but are distinct targets of a void pointer conversion."
clauses = ["expr.const.core", "expr.static.cast"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
struct Box {
  int member;
};
constexpr Box box{42};
constexpr const void *p = &box;
constexpr auto result = static_cast<const int *>(p); // cf-fail
