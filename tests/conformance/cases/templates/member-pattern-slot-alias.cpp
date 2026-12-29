/* cf-test
purpose = "Map an enclosing alias to its original parameter."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using First = A;
  template<class U> First get(U);
};
template<class X, class Y> template<class V> X Box<X, Y>::get(V v) { return v; }
Box<int, int> b;
int main() { return b.get(42); }
