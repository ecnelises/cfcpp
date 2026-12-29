/* cf-test
purpose = "Match a redeclared head that omits a primary default."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class A, class B = int> struct Box {
  using First = B;
  template<class U> First get(U);
};
template<class X, class Y>
template<class V>
typename Box<X, Y>::First Box<X, Y>::get(V v) {
  return v;
}
Box<int, int> b;
int main() { return b.get(42); }
