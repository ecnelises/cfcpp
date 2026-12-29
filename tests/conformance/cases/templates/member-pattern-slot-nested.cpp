/* cf-test
purpose = "Retain the outer parameter position through a nested class."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  struct P {
    template<class U> A get(U);
  };
};
template<class X, class Y> template<class V> X Box<X, Y>::P::get(V v) {
  return v;
}
Box<int, int>::P b;
int main() { return b.get(42); }
