/* cf-test
purpose = "A false static assertion outside a template requires a diagnostic."
clauses = ["dcl.pre"]
mode = "diagnose"
code = "E.static_assert"
*/
static_assert(2 + 2 == 5, "false statement"); // cf-fail
