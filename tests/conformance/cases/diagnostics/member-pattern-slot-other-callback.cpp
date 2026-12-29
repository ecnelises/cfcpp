/* cf-test
purpose = "Reject an incompatible parameter in the callback type."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class T> using F = int (*)(T);
template<class A, class B> struct Box {
  template<class U> int get(F<A>, U);
};
template<class X, class Y>
template<class V> // cf-fail
int Box<X, Y>::get(int (*v)(Y), V x) {
  return v(x);
}
Box<int, int> b;
int main() { return 42; }
