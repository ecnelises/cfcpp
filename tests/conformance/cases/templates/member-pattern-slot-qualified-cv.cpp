/* cf-test
purpose = "Keep const on the pointed-to type after qualified alias expansion."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using First = A const *;
  template<class U> First get(U);
};
template<class X, class Y>
template<class V>
typename Box<X, Y>::First Box<X, Y>::get(V v) {
  return v;
}
Box<int, int> b;
int main() {
  int n = 42;
  return *b.get(&n);
}
