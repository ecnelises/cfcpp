/* cf-test
purpose = "A cast to integer zero does not form a null pointer constant"
clauses = ["conv.ptr","expr.static.cast"]
mode = "diagnose"
code = "E.type.conversion"
*/
int* p = static_cast<int>(0); // cf-fail
