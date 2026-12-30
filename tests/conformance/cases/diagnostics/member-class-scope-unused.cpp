/* cf-test
purpose = "Diagnose an undeclared and unused member before any instantiation."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.member.definition"
*/
struct A {};
template<class T> struct A::B {}; // cf-fail
int main() { return 42; }
