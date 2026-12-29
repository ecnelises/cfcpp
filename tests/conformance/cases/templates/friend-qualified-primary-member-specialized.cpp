/* cf-test
purpose = "Address a member template of an explicitly specialized class."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class V> struct A {};
template<> struct A<int> {
  template<class T> int f(T v) { return v.n; }
};
class X {
  template<class T> friend int A<int>::f(T);
  int n = 42;
};
int main() { return A<int>{}.f(X{}); }
