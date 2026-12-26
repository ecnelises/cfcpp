/* cf-test
purpose = "Check a C variable against an earlier C function in another namespace."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace A { extern "C" int read(); }
namespace B { extern "C" int read; } // cf-fail
