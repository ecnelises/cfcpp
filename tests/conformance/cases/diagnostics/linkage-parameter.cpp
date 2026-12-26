/* cf-test
purpose = "A C function name cannot select two parameter lists across namespaces."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace A { extern "C" int f(int); }
namespace B { extern "C" int f(double); } // cf-fail
