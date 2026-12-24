/* cf-test
purpose = "A non-template forward declaration with a deduced return type cannot bind a result."
clauses = ["dcl.contract.res"]
mode = "diagnose"
code = "E.contract.result"
years = [26]
*/
auto f() post(r : r > 0); // cf-fail
