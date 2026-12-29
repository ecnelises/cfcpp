/* cf-test
purpose = "Use a qualified alias without changing the enclosing names."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using First = A;
  template<class U> First get(U);
};
template<class A, class B>
template<class V>
typename Box<A, B>::First Box<A, B>::get(V v) {
  return v;
}
Box<int, int> b;
int main() { return b.get(42); }
