/* cf-test
purpose = "Reject a parameter of the wrong enclosing position."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  template<class U> int get(A, U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(Y v, V) { // cf-fail
  return v;
}
Box<int, int> b;
int main() { return 42; }
