/* cf-test
purpose = "Match the enclosing type of a by-value parameter."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  template<class U> int get(A, U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(X v, V) {
  return v;
}
Box<int, int> b;
int main() { return b.get(42, 0); }
