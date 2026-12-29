/* cf-test
purpose = "Use different actual types for the enclosing parameters."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  template<class U> int get(A, U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(X v, V) {
  return v;
}
Box<short, long> b;
int main() { return b.get(short(42), 0); }
