/* cf-test
purpose = "Names in an assumption must be found"
clauses = ["dcl.attr.assume"]
mode = "diagnose"
code = "E.lookup.name"
years = [23, 26]
*/
void f() { [[assume(missing)]]; } // cf-fail
