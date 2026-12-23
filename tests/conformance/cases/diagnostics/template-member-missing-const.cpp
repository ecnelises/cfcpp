/* cf-test
purpose = "Require matching cv-qualification on a separately defined member."
clauses = ["temp.mem.func","dcl.fct"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {
  int f() const;
};
template <class T> int X<T>::f() { return 1; } // cf-fail
X<int> x;
