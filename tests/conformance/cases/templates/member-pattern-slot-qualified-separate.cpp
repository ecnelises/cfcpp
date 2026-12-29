/* cf-test
purpose = "Resolve the head used to define a nested class out of line."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  struct S;
};
template<class R, class Q> struct Box<R, Q>::S {
  using First = R;
  template<class U> First get(U);
};
template<class X, class Y>
template<class V>
typename Box<X, Y>::S::First Box<X, Y>::S::get(V v) {
  return v;
}
Box<int, int>::S b;
int main() { return b.get(42); }
