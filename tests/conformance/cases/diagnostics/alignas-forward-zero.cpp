/* cf-test
purpose = "A zero alignment on a declaration still requires an alignment-specifier on the definition."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.redeclaration"
*/
struct alignas(0) A;
struct A { char a; }; // cf-fail
