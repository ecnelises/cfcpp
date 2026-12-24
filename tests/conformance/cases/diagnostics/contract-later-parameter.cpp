/* cf-test
purpose = "The postcondition requires const even on a definition omitting it."
clauses = ["dcl.contract.func"]
mode = "diagnose"
code = "E.contract.parameter"
years = [26]
*/
int f(const int n) post(n > 0); // cf-fail
int f(int x) { return x; }
