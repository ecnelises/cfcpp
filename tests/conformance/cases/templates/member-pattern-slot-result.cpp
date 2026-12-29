/* cf-test
purpose = "Bind a renamed return type to the first slot."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  template<class U> A get(U);
};
template<class X, class Y> template<class V> X Box<X, Y>::get(V v) { return v; }
Box<int, int> b;
int main() { return b.get(42); }
