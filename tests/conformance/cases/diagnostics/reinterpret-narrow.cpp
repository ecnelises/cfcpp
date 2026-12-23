/* cf-test
purpose = "The integer result must be able to represent all pointer values."
clauses = ["expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int *p;
auto x = reinterpret_cast<unsigned>(p); // cf-fail
