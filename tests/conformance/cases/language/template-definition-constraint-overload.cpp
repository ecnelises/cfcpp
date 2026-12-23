/* cf-test
purpose = "Select disjoint constrained definitions inside different specializations."
clauses = ["temp.mem.func","temp.constr"]
mode = "run"
result = 42
*/
template <class T> struct S {
  int f()
    requires(sizeof(T) == 4);
  int f()
    requires(sizeof(T) == 1);
};
template <class T>
int S<T>::f()
  requires(sizeof(T) == 4)
{
  return 20;
}
template <class T>
int S<T>::f()
  requires(sizeof(T) == 1)
{
  return 22;
}
int main() { return S<int>().f() + S<char>().f(); }
