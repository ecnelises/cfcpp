/* cf-test
purpose = "Check contextual conversion to bool in assumptions"
clauses = ["dcl.attr.assume"]
mode = "diagnose"
code = "E.type.conversion"
years = [23, 26]
*/
void f() { [[assume((void)0)]]; } // cf-fail
