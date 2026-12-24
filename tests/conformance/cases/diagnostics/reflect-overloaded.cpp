/* cf-test
purpose = "Reject reflection of an unresolved overload set"
clauses = ["expr.reflect"]
mode = "diagnose"
code = "E.reflect.overload"
years = [26]
*/
int f(int);
int f(double);
constexpr auto x = ^^f; // cf-fail
