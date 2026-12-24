/* cf-test
purpose = "Exclude top-level comma from a conditional-expression"
clauses = ["dcl.attr.assume"]
mode = "diagnose"
code = "E.attribute.assume"
years = [23, 26]
*/
void f(int n) { [[assume(n, true)]]; } // cf-fail
