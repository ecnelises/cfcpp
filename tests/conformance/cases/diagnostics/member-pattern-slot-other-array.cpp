/* cf-test
purpose = "Check the slot of the array element."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  template<class U> int get(A (&v)[2], U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(Y (&v)[2], V) { // cf-fail
  return v[1];
}
Box<int, int> b;
int main() { return 42; }
