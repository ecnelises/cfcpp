/* cf-test
purpose = "Bind an inline nested method to the specialized field type."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  T n;
  T f() { return n; }
};
int main() {
  X<int>::S s{42};
  return s.f();
}
