/* cf-test
purpose = "Implicit adjustment to a base pointer cannot strip volatile."
clauses = ["conv.ptr", "conv.qual"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct A {}; struct B : A {};
A* f(volatile B* b) { return b; } // cf-fail
