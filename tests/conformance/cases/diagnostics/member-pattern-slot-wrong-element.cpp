/* cf-test
purpose = "Preserve the slot under a pointer to const."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  using First = A const *;
  template<class U> First get(U);
};
template<class X, class Y> template<class V> Y const *Box<X, Y>::get(V v) { // cf-fail
  return v;
}
Box<int, int> b;
int main() { return 42; }
