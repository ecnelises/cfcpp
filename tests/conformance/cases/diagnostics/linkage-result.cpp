/* cf-test
purpose = "A C function name cannot have different return types across scopes."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace A { extern "C" int test(); }
namespace B { extern "C" long test(); } // cf-fail
