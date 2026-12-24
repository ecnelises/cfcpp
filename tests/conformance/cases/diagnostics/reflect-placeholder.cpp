/* cf-test
purpose = "An undeduced placeholder cannot be reflected"
clauses = ["expr.reflect"]
mode = "diagnose"
code = "E.reflect.placeholder"
years = [26]
*/
constexpr auto x = ^^auto; // cf-fail
