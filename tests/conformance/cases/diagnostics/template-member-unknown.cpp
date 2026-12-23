/* cf-test
purpose = "Reject an out-of-class definition with no matching member declaration."
clauses = ["temp.mem.func"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {};
template <class T> int X<T>::unknown() { return 1; } // cf-fail
X<int> x;
