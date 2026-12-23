/* cf-test
purpose = "Preserve static member status without repeating the static specifier."
clauses = ["temp.mem.func","class.static.mfct"]
mode = "run"
result = 42
*/
template <class T> struct S {
  static int f(T);
};
template <class X> int S<X>::f(X x) { return 2 * x; }
int main() { return S<int>::f(21); }
