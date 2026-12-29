/* cf-test
purpose = "Follow a chain of aliases in the original class context."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using First = A;
  using Next = First;
  template<class U> Next get(U);
};
template<class X, class Y> template<class V> X Box<X, Y>::get(V v) { return v; }
Box<int, int> b;
int main() { return b.get(42); }
