/* cf-test
purpose = "Converting a potentially throwing member function pointer cannot add noexcept."
clauses = ["conv.fctptr", "conv.mem"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct A { void f(); };
struct B : A {};
void (B::*pointer)() noexcept = &A::f; // cf-fail
