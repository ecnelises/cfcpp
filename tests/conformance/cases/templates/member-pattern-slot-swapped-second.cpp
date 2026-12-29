/* cf-test
purpose = "Recover the second slot in a renamed qualifier."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using First = B;
  template<class U> First get(U);
};
template<class B, class A>
template<class V>
typename Box<B, A>::First Box<B, A>::get(V v) {
  return v;
}
Box<int, int> b;
int main() { return b.get(42); }
