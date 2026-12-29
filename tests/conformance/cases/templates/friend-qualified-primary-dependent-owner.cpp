/* cf-test
purpose = "Resolve the enclosing class argument when granting friendship."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class V> struct A {
  template<class T> int f(T v) { return v.n; }
};
template<class K> class X {
  template<class T> friend int A<K>::f(T);
  int n = 42;
};
int main() { return A<long>{}.f(X<long>{}); }
