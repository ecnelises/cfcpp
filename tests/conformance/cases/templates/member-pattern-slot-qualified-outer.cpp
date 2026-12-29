/* cf-test
purpose = "Select an enclosing alias from a nested class."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using First = A;
  struct S {
    template<class U> First get(U);
  };
};
template<class X, class Y>
template<class V>
typename Box<X, Y>::First Box<X, Y>::S::get(V v) {
  return v;
}
Box<int, int>::S b;
int main() { return b.get(42); }
