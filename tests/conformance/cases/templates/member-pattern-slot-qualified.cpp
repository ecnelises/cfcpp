/* cf-test
purpose = "Match a fully qualified alias to an unqualified parameter."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using First = A;
  template<class U> A get(U);
};
template<class X, class Y>
template<class V>
typename Box<X, Y>::First Box<X, Y>::get(V v) {
  return v;
}
Box<int, int> b;
int main() { return b.get(42); }
