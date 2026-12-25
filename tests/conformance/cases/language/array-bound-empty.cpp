/* cf-test
purpose = "Require an element to deduce an array bound even in unevaluated operands"
clauses = ["dcl.init.aggr", "expr.type.conv"]
mode = "diagnose"
code = "E.type.array"
*/
using A = long[];
int n = sizeof(A{}); // cf-fail
