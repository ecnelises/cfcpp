/* cf-test
purpose = "Require a matching declaration in the named nested class."
clauses = ["temp.mem.class","temp.mem.func"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {
  struct Inner {};
};
template <class T> int X<T>::Inner::f() { return 42; } // cf-fail
X<int> x;
