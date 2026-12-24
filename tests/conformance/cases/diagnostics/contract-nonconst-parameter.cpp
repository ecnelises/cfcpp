/* cf-test
purpose = "Postconditions cannot odr-use a mutable value parameter."
clauses = ["dcl.contract.func", "basic.def.odr"]
mode = "diagnose"
code = "E.contract.parameter"
years = [26]
*/
int f(int n) post(n > 0); // cf-fail
