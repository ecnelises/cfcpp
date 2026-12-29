/* cf-test
purpose = "Reject the wrong slot through a separately defined member alias."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  struct S;
};
template<class R, class Q> struct Box<R, Q>::S {
  using First = R;
  template<class U> First get(U);
};
template<class X, class Y> template<class V> Y Box<X, Y>::S::get(V v) { // cf-fail
  return v;
}
Box<int, int>::S b;
int main() { return 42; }
