/* cf-test
purpose = "A data member pointer conversion cannot remove const qualification from the member."
clauses = ["conv.mem", "conv.qual"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct A { const int x; };
struct B : A {};
int B::*p = &A::x; // cf-fail
