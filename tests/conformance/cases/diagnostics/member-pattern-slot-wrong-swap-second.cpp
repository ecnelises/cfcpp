/* cf-test
purpose = "Reject the wrong position in a swapped two-parameter head."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  using First = B;
  template<class U> First get(U);
};
template<class B, class A> template<class V> B Box<B, A>::get(V v) { return v; } // cf-fail
Box<int, int> b;
int main() { return 42; }
