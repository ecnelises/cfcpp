/* cf-test
purpose = "Reject a different parameter even if an alias hides the original name."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  using First = A;
  template<class U> First get(U);
};
template<class X, class Y> template<class V> Y Box<X, Y>::get(V v) { return v; } // cf-fail
Box<int, int> b;
int main() { return 42; }
