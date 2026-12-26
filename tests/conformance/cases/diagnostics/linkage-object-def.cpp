/* cf-test
purpose = "A C object cannot be defined in two namespaces."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.definition"
*/
namespace A { extern "C" { int total; } }
namespace B { extern "C" { int total; } } // cf-fail
