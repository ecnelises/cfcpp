/* cf-test
purpose = "Expand a callback alias with an enclosing type."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> using F = int (*)(T);
template<class A, class B> struct Box {
  template<class U> int get(F<A>, U);
};
template<class X, class Y>
template<class V>
int Box<X, Y>::get(int (*v)(X), V x) {
  return v(x);
}
int go(int n) { return n; }
Box<int, int> b;
int main() { return b.get(go, 42); }
