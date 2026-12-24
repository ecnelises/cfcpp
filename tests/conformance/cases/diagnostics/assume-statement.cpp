/* cf-test
purpose = "Apply an assumption only to a null statement"
clauses = ["dcl.attr.assume"]
mode = "diagnose"
code = "E.attribute.assume"
years = [23, 26]
*/
void f() { [[assume(true)]] int x; } // cf-fail
