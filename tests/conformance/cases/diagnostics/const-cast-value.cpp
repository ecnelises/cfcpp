/* cf-test
purpose = "Only pointers and references can be targets of const_cast."
clauses = ["expr.const.cast"]
mode = "diagnose"
code = "E.cast.const"
*/
auto x = const_cast<int>(1); // cf-fail
