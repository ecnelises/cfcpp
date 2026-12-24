/* cf-test
purpose = "A void function has no result to bind."
clauses = ["dcl.contract.res"]
mode = "diagnose"
code = "E.contract.result"
years = [26]
*/
void f() post(r : true); // cf-fail
