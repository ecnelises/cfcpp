/* cf-test
purpose = "An alignment on a class key may not appear in an elaborated type specifier used as the type of a pointer."
clauses = ["dcl.align", "dcl.type.elab"]
mode = "diagnose"
code = "E.align.target"
*/
struct X;
struct alignas(8) X* ptr; // cf-fail
