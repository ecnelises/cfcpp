/* cf-test
purpose = "Reject repeated namespace decomposition names."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [26]
*/
int a[] = {1, 2};
auto [_, _] = a; // cf-fail
