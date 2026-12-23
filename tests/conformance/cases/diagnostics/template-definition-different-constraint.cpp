/* cf-test
purpose = "Compare constraints before substitution even when both are false."
clauses = ["temp.mem.func","temp.constr"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {
  int f()
    requires(sizeof(T) == 1);
};
template <class T>
int X<T>::f() // cf-fail
  requires(sizeof(T) == 2)
{
  return 42;
}
X<int> x;
