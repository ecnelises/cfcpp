/* cf-test
purpose = "Compose enclosing and inner parameters in a class template-id."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  A n;
};
template<class A, class B> struct Box {
  template<class U> int get(Pair<A, U>, U);
};
template<class X, class Y>
template<class V>
int Box<X, Y>::get(Pair<X, V> v, V) {
  return v.n;
}
Box<int, int> b;
int main() { return b.get(Pair<int, int>{42}, 0); }
