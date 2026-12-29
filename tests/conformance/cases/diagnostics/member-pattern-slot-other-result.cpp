/* cf-test
purpose = "Reject a substituted equal type taken from another slot."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  template<class U> A get(U);
};
template<class X, class Y> template<class V> Y Box<X, Y>::get(V v) { return v; } // cf-fail
Box<int, int> b;
int main() { return 42; }
