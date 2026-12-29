/* cf-test
purpose = "Normalize cv spelling before comparing enclosing positions."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  template<class U> int get(const A &, U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(X const &v, V) {
  return v;
}
Box<int, int> b;
int main() {
  int n = 42;
  return b.get(n, 0);
}
