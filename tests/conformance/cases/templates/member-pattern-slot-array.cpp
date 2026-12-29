/* cf-test
purpose = "Preserve the element type of an array reference."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class A, class B> struct Box {
  template<class U> int get(A (&v)[2], U);
};
template<class X, class Y> template<class V> int Box<X, Y>::get(X (&v)[2], V) {
  return v[1];
}
Box<int, int> b;
int main() {
  int arr[2]{0, 42};
  return b.get(arr, 0);
}
