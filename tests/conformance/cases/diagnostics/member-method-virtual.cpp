/* cf-test
purpose = "A conversion of a member function pointer through a virtual base is ill-formed."
clauses = ["conv.mem", "class.mi"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct A { int f(); };
struct B : virtual A {};
int (B::*p)() = &A::f; // cf-fail
