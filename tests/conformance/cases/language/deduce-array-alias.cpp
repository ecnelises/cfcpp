/* cf-test
purpose = "A non-deduced nested alias for the element does not hide the array bound."
clauses = ["temp.deduct.type","temp.deduct.call"]
mode = "run"
result = 42
*/
template <class T> struct Id {
  using type = T;
};
template <class T> using Same = typename Id<T>::type;
template <unsigned N> int n(Same<int> (&a)[N]) { return N; }
int main() {
  int a[2];
  return n(a) + 40;
}
