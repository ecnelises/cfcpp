/* cf-test
purpose = "A grant for the matching owner specialization excludes other owners."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
template<class V> struct A {
  template<class T> int f(T v) { return v.n; } // cf-fail
};
template<class K> class X {
  template<class T> friend int A<K>::f(T);
  int n = 42;
};
int main() { return A<int>{}.f(X<long>{}); }
