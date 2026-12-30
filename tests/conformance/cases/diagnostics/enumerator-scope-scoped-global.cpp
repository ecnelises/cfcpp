/* cf-test
purpose = "Reject global qualification for a member of an enum struct."
clauses = ["dcl.enum", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
enum struct E : int { A = 40, B = ::A + 2 }; // cf-fail
int main() { return int(E::B); }
