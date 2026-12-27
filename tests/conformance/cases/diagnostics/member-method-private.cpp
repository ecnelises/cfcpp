/* cf-test
purpose = "A member function pointer cannot be converted through an inaccessible base from outside the class."
clauses = ["conv.mem", "class.access.base"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct A { int f(); };
struct B : private A {};
int (B::*p)() = &A::f; // cf-fail
