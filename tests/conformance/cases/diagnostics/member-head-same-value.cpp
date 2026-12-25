/* cf-test
purpose = "Two enclosing parameters with the same eventual type still have distinct positions."
clauses = ["temp.mem", "temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  template<class U> A get(U);
};
template<class X, class Y> template<class V> Y Box<X, Y>::get(V v) { return v; } // cf-fail
Box<int, int> b;
