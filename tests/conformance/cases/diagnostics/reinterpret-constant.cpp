/* cf-test
purpose = "An evaluated pointer reinterpretation disqualifies constant evaluation."
clauses = ["expr.reinterpret.cast", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
int value;
constexpr auto p = reinterpret_cast<unsigned *>(&value); // cf-fail
