/* cf-test
purpose = "Keep the second slot distinct when matching an alias."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  using Second = B;
  template<class U> Second get(U);
};
template<class X, class Y> template<class V> X Box<X, Y>::get(V v) { return v; } // cf-fail
Box<int, int> b;
int main() { return 42; }
