/* cf-test
purpose = "A pointer to data member cannot be converted to point into a virtual base subobject."
clauses = ["conv.mem", "class.mi"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct A { int x; };
struct B : virtual A {};
int B::*p = &A::x; // cf-fail
