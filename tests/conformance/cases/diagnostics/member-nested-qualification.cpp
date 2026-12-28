/* cf-test
purpose = "Adding cv below a mutable intermediate pointer in a pointer-to-member would allow storing an invalid pointer."
clauses = ["conv.qual", "conv.mem"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct C { int *value; };
const int *C::*bad = &C::value; // cf-fail
