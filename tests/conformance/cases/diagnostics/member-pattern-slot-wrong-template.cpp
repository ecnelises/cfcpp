/* cf-test
purpose = "Reject an identity alias applied to the other parameter."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class T> using R = T;
template<class A, class B> struct Box {
  template<class U> A get(U);
};
template<class X, class Y> template<class V> R<Y> Box<X, Y>::get(V v) { // cf-fail
  return v;
}
Box<int, int> b;
int main() { return 42; }
