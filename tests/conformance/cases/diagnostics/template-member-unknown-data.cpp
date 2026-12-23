/* cf-test
purpose = "Reject the definition of a static member not declared in the class."
clauses = ["temp.static","class.static.data"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {};
template <class T> int X<T>::n = 1; // cf-fail
X<int> x;
