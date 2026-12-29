/* cf-test
purpose = "Define a method after constructing an object of the nested class."
clauses = ["class.nest"]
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
X<int>::S s{42};
template<class U> U X<U>::S::f() { return n; }
int main() { return s.f(); }
