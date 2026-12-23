/* cf-test
purpose = "Distinguish lvalue and rvalue qualified definitions of a class template member."
clauses = ["temp.mem.func","dcl.fct"]
mode = "run"
result = 42
*/
template <class T> struct S {
  int f() &;
  int f() &&;
};
template <class U> int S<U>::f() & { return 20; }
template <class U> int S<U>::f() && { return 22; }
int main() {
  S<int> s;
  return s.f() + S<char>().f();
}
