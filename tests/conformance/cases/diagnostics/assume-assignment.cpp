/* cf-test
purpose = "Exclude top-level assignment from a conditional-expression"
clauses = ["dcl.attr.assume"]
mode = "diagnose"
code = "E.attribute.assume"
years = [23, 26]
*/
void f(int n) { [[assume(n = 1)]]; } // cf-fail
