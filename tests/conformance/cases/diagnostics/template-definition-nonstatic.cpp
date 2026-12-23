/* cf-test
purpose = "Reject a definition for a non-static field at namespace scope."
clauses = ["class.mem","class.static.data"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {
  int n;
};
template <class T> int X<T>::n = 42; // cf-fail
X<int> x;
