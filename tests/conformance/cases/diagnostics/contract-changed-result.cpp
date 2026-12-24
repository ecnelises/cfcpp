/* cf-test
purpose = "The presence of a result binding participates in correspondence."
clauses = ["dcl.contract.func"]
mode = "diagnose"
code = "E.contract.redeclaration"
years = [26]
*/
int f() post(r : true);
int f() post(true); // cf-fail
