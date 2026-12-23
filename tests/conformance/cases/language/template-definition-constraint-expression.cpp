/* cf-test
purpose = "Match a parenthesized requires clause in an external definition."
clauses = ["temp.mem.func","temp.constr"]
mode = "run"
result = 42
*/
template <class T> struct S {
  int f()
    requires(sizeof(T) > 0);
};
template <class T>
int S<T>::f()
  requires(sizeof(T) > 0)
{
  return 42;
}
int main() { return S<int>().f(); }
