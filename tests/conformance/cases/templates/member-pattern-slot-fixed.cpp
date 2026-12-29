/* cf-test
purpose = "Match a fixed class alias with its underlying type."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using Ret = int;
  template<class U> Ret get(U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(V v) {
  return v;
}
Box<int, int> b;
int main() { return b.get(42); }
