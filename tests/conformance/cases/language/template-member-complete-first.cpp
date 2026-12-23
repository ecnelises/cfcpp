/* cf-test
purpose = "Install a new definition on a previously completed class specialization."
clauses = ["temp.mem.func","temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct S {
  int f();
};
S<int> s;
template <class T> int S<T>::f() { return 42; }
int main() { return s.f(); }
