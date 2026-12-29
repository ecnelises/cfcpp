/* cf-test
purpose = "Swap the spellings of the parameters while preserving their positions."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using First = A;
  template<class U> First get(U);
};
template<class B, class A>
template<class V>
typename Box<B, A>::First Box<B, A>::get(V v) {
  return v;
}
Box<int, int> b;
int main() { return b.get(42); }
