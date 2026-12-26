/* cf-test
purpose = "A declaration with unknown bound cannot hide conflicting known bounds for a C object."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace A { extern "C" int array[3]; }
namespace B { extern "C" int array[]; }
namespace C { extern "C" int array[4]; } // cf-fail
