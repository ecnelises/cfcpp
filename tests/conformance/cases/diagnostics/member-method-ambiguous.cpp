/* cf-test
purpose = "A conversion of a member function pointer through an ambiguous base is ill-formed."
clauses = ["conv.mem", "class.mi"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct A { int f(); };
struct B : A {};
struct C : A {};
struct D : B, C {};
int (D::*p)() = &A::f; // cf-fail
