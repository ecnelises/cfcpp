/* cf-test
purpose = "A void call cannot be paired with a non-void operand"
clauses = ["expr.cond"]
mode = "diagnose"
code = "E.type.conditional"
*/
void effect();
int f(){return true ? 42 : effect();} // cf-fail
