/* cf-test
purpose = "Resolve a qualified alias of the current partial specialization."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class, class> struct Box;
template<class A, class B> struct Box<A *, B> {
  using First = A;
  template<class U> First get(U);
};
template<class X, class Y>
template<class V>
typename Box<X *, Y>::First Box<X *, Y>::get(V v) {
  return v;
}
Box<int *, int> b;
int main() { return b.get(42); }
