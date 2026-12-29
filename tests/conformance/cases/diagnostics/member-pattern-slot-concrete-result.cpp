/* cf-test
purpose = "Do not replace a dependent result with a coinciding concrete type."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  template<class U> A get(U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(V v) { // cf-fail
  return v;
}
Box<int, int> b;
int main() { return 42; }
