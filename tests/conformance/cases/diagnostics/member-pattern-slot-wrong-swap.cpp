/* cf-test
purpose = "Distinguish spelling from position under a renaming."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  using First = A;
  template<class U> First get(U);
};
template<class B, class A> template<class V> A Box<B, A>::get(V v) { return v; } // cf-fail
Box<int, int> b;
int main() { return 42; }
