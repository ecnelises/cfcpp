/* cf-test
purpose = "Preserve the element slot of the partial specialization."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class, class> struct Box;
template<class A, class B> struct Box<A *, B> {
  using First = A;
  template<class U> First get(U);
};
template<class X, class Y> template<class V> Y Box<X *, Y>::get(V v) { // cf-fail
  return v;
}
Box<int *, int> b;
int main() { return 42; }
