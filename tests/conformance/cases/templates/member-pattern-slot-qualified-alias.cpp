/* cf-test
purpose = "Match an unqualified member alias to its qualified form."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using First = A;
  template<class U> First get(U);
};
template<class X, class Y>
template<class V>
typename Box<X, Y>::First Box<X, Y>::get(V v) {
  return v;
}
Box<int, int> b;
int main() { return b.get(42); }
