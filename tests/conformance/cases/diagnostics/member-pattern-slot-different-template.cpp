/* cf-test
purpose = "Distinguish different primary templates with equal arguments."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class T> struct L {
  T n;
};
template<class T> struct R {
  T n;
};
template<class A, class B> struct Box {
  template<class U> int get(L<A>, U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(R<X> v, V) { // cf-fail
  return v.n;
}
Box<int, int> b;
int main() { return 42; }
