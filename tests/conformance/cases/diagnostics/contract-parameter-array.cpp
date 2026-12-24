/* cf-test
purpose = "A parameter declared as an array adjusts to a non-const pointer."
clauses = ["dcl.contract.func", "dcl.fct"]
mode = "diagnose"
code = "E.contract.parameter"
years = [26]
*/
int f(const int a[2]) post(r : r == a[0]); // cf-fail
