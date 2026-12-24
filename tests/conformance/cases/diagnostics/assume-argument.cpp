/* cf-test
purpose = "Require an assumption argument"
clauses = ["dcl.attr.assume"]
mode = "diagnose"
code = "E.attribute.assume"
years = [23, 26]
*/
void f() { [[assume]]; } // cf-fail
