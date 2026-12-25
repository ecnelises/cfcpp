/* cf-test
purpose = "The defining class declaration repeats any alignment on an earlier declaration."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.redeclaration"
*/
struct alignas(16) A;
struct A { char a; }; // cf-fail
