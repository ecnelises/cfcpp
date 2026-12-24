/* cf-test
purpose = "All predicates must be repeated in the same order."
clauses = ["dcl.contract.func"]
mode = "diagnose"
code = "E.contract.redeclaration"
years = [26]
*/
int f(int n) pre(n > 0) pre(n < 10);
int f(int n) pre(n < 10) pre(n > 0); // cf-fail
