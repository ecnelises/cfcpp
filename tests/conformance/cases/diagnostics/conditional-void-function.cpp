/* cf-test
purpose = "A void pointer does not supply a composite type with a function pointer"
clauses = ["expr.cond","expr.type"]
mode = "diagnose"
code = "E.type.conditional"
*/
void f();
auto test(void* data){return true ? data : &f;} // cf-fail
