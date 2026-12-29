/* cf-test
purpose = "Follow the current instantiation through a nested class."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  struct S {
    using First = A;
    template<class U> First get(U);
  };
};
template<class X, class Y>
template<class V>
typename Box<X, Y>::S::First Box<X, Y>::S::get(V v) {
  return v;
}
Box<int, int>::S b;
int main() { return b.get(42); }
