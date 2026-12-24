/* cf-test
purpose = "Reject contract specifiers on a deleted definition."
clauses = ["dcl.contract.func"]
mode = "diagnose"
code = "E.contract.function"
years = [26]
*/
void f() post(true) = delete; // cf-fail
