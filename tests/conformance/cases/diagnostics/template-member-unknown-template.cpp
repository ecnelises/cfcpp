/* cf-test
purpose = "Reject an undeclared member template of an ordinary class."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.member.definition"
*/
struct X {};
template <class T> int X::unknown(T) { return 1; } // cf-fail
