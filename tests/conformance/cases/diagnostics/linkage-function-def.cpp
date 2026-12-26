/* cf-test
purpose = "A C function cannot be defined in two namespaces."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.definition"
*/
namespace A { extern "C" int h() { return 0; } }
namespace B { extern "C" int h() { return 1; } } // cf-fail
