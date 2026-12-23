/* cf-test
purpose = "Require a matching parameter type for an out-of-class definition."
clauses = ["temp.mem.func"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {
  int f(T);
};
template <class U> int X<U>::f(U *) { return 1; } // cf-fail
X<int> x;
