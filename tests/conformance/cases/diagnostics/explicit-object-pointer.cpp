/* cf-test
purpose = "Reject this in an ordinary function pointer declarator"
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.object.context"
years = [23,26]
*/
using F = int (*)(this int x); // cf-fail
