/* cf-test
purpose = "Reject incompatible types for a C object in separate namespaces."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace A { extern "C" int size; }
namespace B { extern "C" long size; } // cf-fail
