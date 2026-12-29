/* cf-test
purpose = "Preserve parameter identity under const qualification."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  template<class U> int get(const A &, U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(Y const &v, V) { // cf-fail
  return v;
}
Box<int, int> b;
int main() { return 42; }
