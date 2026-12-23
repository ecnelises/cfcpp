/* cf-test
purpose = "Require the outer template head to include its constraint."
clauses = ["temp.mem.func","temp.constr"]
mode = "diagnose"
code = "E.template.member"
*/
template <class T>
  requires(sizeof(T) > 0)
struct X {
  int f();
};
template <class T> int X<T>::f() { return 42; } // cf-fail
X<int> x;
