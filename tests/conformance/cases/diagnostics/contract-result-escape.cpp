/* cf-test
purpose = "A result binding is visible only in its own predicate."
clauses = ["basic.scope.contract", "dcl.contract.res"]
mode = "diagnose"
code = "E.lookup.name"
years = [26]
*/
int f() post(n : n > 0) post(n > 1) { return 42; } // cf-fail
