/* cf-test
purpose = "Changing the pointee type is not a qualification conversion."
clauses = ["expr.const.cast"]
mode = "diagnose"
code = "E.cast.const"
*/
int *p;
auto x = const_cast<double *>(p); // cf-fail
