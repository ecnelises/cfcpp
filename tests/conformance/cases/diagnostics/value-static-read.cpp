/* cf-test
purpose = "A pointer constant does not permit constant evaluation of the mutable value"
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
int values[2] = {1, 42};
constexpr int *p = values + 1;
static_assert(*p == 42); // cf-fail
