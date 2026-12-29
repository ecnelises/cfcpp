/* cf-test
purpose = "Trace an alias back to the second slot."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using Second = B;
  template<class U> Second get(U);
};
template<class X, class Y> template<class V> Y Box<X, Y>::get(V v) { return v; }
Box<int, int> b;
int main() { return b.get(42); }
