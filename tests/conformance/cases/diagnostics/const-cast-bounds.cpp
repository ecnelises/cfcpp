/* cf-test
purpose = "A pointer const_cast must preserve the array bound."
clauses = ["expr.const.cast"]
mode = "diagnose"
code = "E.cast.const"
*/
int a[2];
auto p = const_cast<const int (*)[]>(&a); // cf-fail
