/* cf-test
purpose = "Check enclosing positions inside a dependent class template-id."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Pair {
  A n;
};
template<class A, class B> struct Box {
  template<class U> int get(Pair<A, U>, U);
};
template<class X, class Y>
template<class V> // cf-fail
int Box<X, Y>::get(Pair<Y, V> v, V) {
  return v.n;
}
Box<int, int> b;
int main() { return 42; }
