/* cf-test
purpose = "Resolve an unqualified recursive call in the same specialization."
clauses = ["temp.mem.func","basic.scope.class"]
mode = "run"
result = 42
*/
template <class T> struct S {
  int f(int);
};
template <class T> int S<T>::f(int n) { return n ? 1 + f(n - 1) : 0; }
int main() { return S<bool>().f(42); }
