/* cf-test
purpose = "Reject a free function declaring an object parameter"
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.object.context"
years = [23,26]
*/
int f(this int a) { return a; } // cf-fail
