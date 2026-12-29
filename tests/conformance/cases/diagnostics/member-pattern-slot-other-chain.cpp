/* cf-test
purpose = "Preserve dependent identity through chained aliases."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  using First = A;
  using Next = First;
  template<class U> Next get(U);
};
template<class X, class Y> template<class V> Y Box<X, Y>::get(V v) { return v; } // cf-fail
Box<int, int> b;
int main() { return 42; }
