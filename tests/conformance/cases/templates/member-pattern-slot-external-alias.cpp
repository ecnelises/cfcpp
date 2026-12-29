/* cf-test
purpose = "Expand an identity alias in a separately defined result."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> using R = T;
template<class A, class B> struct Box {
  template<class U> A get(U);
};
template<class X, class Y> template<class V> R<X> Box<X, Y>::get(V v) {
  return v;
}
Box<int, int> b;
int main() { return b.get(42); }
