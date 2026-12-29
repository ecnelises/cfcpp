/* cf-test
purpose = "Match a parameter after expansion of a member alias."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  using First = A;
  template<class U> int get(First, U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(X v, V) {
  return v;
}
Box<int, int> b;
int main() { return b.get(42, 0); }
