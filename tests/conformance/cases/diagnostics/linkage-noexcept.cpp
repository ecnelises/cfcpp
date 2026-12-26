/* cf-test
purpose = "Check the exception specification of a C function across namespaces."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace A { extern "C" int start() noexcept; }
namespace B { extern "C" int start(); } // cf-fail
