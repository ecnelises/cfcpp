/* cf-test
purpose = "A member requirement on an incomplete specialization removes a function from the viable overloads."
clauses = ["expr.prim.req", "module.import", "temp.constr"]
units = ["units/semantic_local_diagnose.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_local_diagnose;
int main() { return get<int>(); } // cf-fail
