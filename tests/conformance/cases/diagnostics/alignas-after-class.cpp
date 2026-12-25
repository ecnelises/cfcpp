/* cf-test
purpose = "A later declaration cannot add an alignment missing from the class definition."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.redeclaration"
*/
struct A { int n; };
struct alignas(4) A; // cf-fail
