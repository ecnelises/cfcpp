/* cf-test
purpose = "Reject substitution of a fixed type for a dependent parameter."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  using First = A;
  template<class U> int get(First, U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(int v, V) { // cf-fail
  return v;
}
Box<int, int> b;
int main() { return 42; }
