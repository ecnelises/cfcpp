/* cf-test
purpose = "Match the enclosing constrained class template head."
clauses = ["temp.mem.func","temp.constr"]
mode = "run"
result = 42
*/
template <class T>
  requires(sizeof(T) > 0)
struct S {
  int f();
};
template <class T>
  requires(sizeof(T) > 0)
int S<T>::f() {
  return 42;
}
int main() { return S<int>().f(); }
