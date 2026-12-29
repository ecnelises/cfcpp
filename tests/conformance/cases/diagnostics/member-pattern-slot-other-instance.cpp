/* cf-test
purpose = "Do not treat a reversed class template-id as the current instantiation."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  using First = B;
  template<class U> First get(U);
};
template<class X, class Y>
template<class V> // cf-fail
typename Box<Y, X>::First Box<X, Y>::get(V v) {
  return v;
}
Box<int, int> b;
int main() { return 42; }
