/* cf-test
purpose = "Bind a partial specialization alias to the renamed element type."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class, class> struct Box;
template<class A, class B> struct Box<A *, B> {
  using First = A;
  template<class U> First get(U);
};
template<class X, class Y> template<class V> X Box<X *, Y>::get(V v) {
  return v;
}
Box<int *, int> b;
int main() { return b.get(42); }
