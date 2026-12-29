/* cf-test
purpose = "Define a method returning a pointer to the separately defined member."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
  S *f();
};
template<class T> struct X<T>::S {
  T n;
};
template<class U> typename X<U>::S *X<U>::f() {
  static S v{42};
  return &v;
}
int main() {
  X<int> x;
  return x.f()->n;
}
