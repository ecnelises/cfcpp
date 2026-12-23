/* cf-test
purpose = "Retain trailing constraints on out-of-class definitions."
clauses = ["temp.mem.func","temp.constr"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {
  int f()
    requires(sizeof(T) > 0);
};
template <class T> int X<T>::f() { return 42; } // cf-fail
X<int> x;
