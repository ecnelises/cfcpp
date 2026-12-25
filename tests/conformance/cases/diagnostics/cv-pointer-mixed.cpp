/* cf-test
purpose = "Retaining const during a derived pointer conversion cannot justify removing volatile."
clauses = ["conv.ptr", "conv.qual"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct A {}; struct B : A {};
const A* f(const volatile B* b) { return b; } // cf-fail
