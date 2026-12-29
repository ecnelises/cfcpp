/* cf-test
purpose = "Use a private member type inside the enclosing class."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
template<class T> class X {
  struct S;

public:
  static int f() { return S{42}.n; }
};
template<class T> struct X<T>::S {
  T n;
};
int main() { return X<int>::f(); }
