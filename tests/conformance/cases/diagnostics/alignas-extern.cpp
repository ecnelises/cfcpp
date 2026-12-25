/* cf-test
purpose = "An intermediate declaration without alignas does not discard the required alignment of a variable definition."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.redeclaration"
*/
extern int x;
alignas(8) extern int x;
extern int x;
int x; // cf-fail
