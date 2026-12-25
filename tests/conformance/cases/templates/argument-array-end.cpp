/* cf-test
purpose = "Evaluate an in-bounds subscript with a class template pointer argument one past a named constant array."
clauses = ["temp.arg.nontype", "expr.const"]
mode = "constexpr"
*/
constexpr int values[] = {3, 42};
template<const int *P> struct Last {
  static constexpr int value = P[-1];
};
static_assert(Last<values + 2>::value == 42);
