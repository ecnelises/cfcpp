/* cf-test
purpose = "A C object and a C function cannot introduce the same name in separate namespaces."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace A { extern "C" int read; }
namespace B { extern "C" int read(); } // cf-fail
