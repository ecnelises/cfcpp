/* cf-test
purpose = "Reflections have no relational operators"
clauses = ["expr.reflect"]
mode = "diagnose"
code = "E.type.binary"
years = [26]
*/
using I = decltype(^^::);
static_assert(^^int < ^^double); // cf-fail
