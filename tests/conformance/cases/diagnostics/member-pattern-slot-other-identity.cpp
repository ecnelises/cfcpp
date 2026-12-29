/* cf-test
purpose = "Reject an aliased first slot paired with the second."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class T> using R = T;
template<class A, class B> struct Box {
  template<class U> R<A> get(U);
};
template<class X, class Y> template<class V> Y Box<X, Y>::get(V v) { return v; } // cf-fail
Box<int, int> b;
int main() { return 42; }
