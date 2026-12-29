/* cf-test
purpose = "Define a nested method separately with renamed parameters."
clauses = ["class.nest", "temp.mem.func"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  T n;
  T f();
};
template<class U> U X<U>::S::f() { return n; }
int main() {
  X<int>::S s{42};
  return s.f();
}
