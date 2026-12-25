/* cf-test
purpose = "The defining class declaration cannot replace a previous alignment with a different one."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.redeclaration"
*/
struct alignas(8) A;
struct alignas(16) A { char a; }; // cf-fail
