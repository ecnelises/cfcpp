/* cf-test
purpose = "Reject an added trailing constraint on an external definition."
clauses = ["temp.mem.func","temp.constr"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {
  int f();
};
template <class T>
int X<T>::f() // cf-fail
  requires(sizeof(T) > 0)
{
  return 42;
}
X<int> x;
