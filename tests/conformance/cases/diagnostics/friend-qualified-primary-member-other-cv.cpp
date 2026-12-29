/* cf-test
purpose = "Friendship granted to the mutable overload excludes its const sibling."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  template<class V> int f(V v) const { return v.n; } // cf-fail
  template<class T> int f(T v) { return v.n; }
};
class X {
  template<class T> friend int A::f(T);
  int n = 42;
};
int main() {
  const A a;
  return a.f(X{});
}
