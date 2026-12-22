/* cf-test
purpose = "Unrelated object pointer types have no composite pointer type"
clauses = ["expr.cond","expr.type"]
mode = "diagnose"
code = "E.type.conditional"
*/
auto f(int* a,double* b){return true ? a : b;} // cf-fail
