/* cf-test
purpose = "A result binding cannot hide a function parameter."
clauses = ["basic.scope.contract", "dcl.contract.res"]
mode = "diagnose"
code = "E.contract.result"
years = [26]
*/
int f(int n) post(n : n > 0); // cf-fail
