/* cf-test
purpose = "A block-scope extern declaration shares its alignment requirement with the later namespace-scope definition."
clauses = ["dcl.align", "basic.link"]
mode = "diagnose"
code = "E.align.redeclaration"
*/
void f() { alignas(8) extern int value; }
alignas(16) int value; // cf-fail
