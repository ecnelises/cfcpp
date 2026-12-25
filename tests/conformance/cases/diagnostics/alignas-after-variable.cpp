/* cf-test
purpose = "An extern declaration cannot strengthen the alignment of an already defined variable."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.redeclaration"
*/
int x;
alignas(8) extern int x; // cf-fail
