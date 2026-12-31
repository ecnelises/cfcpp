/* cf-test
purpose = "Use an injected name after renaming the outer parameter."
clauses = ["dcl.init", "temp.local"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int n;
  A(int i) : n(i) {}
  int f();
};
template<class U> int A<U>::f() {
  A b(42);
  return b.n;
}
int main() { return A<int>(0).f(); }
