/* cf-test
purpose = "A later parameter supplies the element type while the first argument supplies the bound."
clauses = ["temp.deduct.type","temp.deduct.call"]
mode = "run"
result = 42
*/
template <class T> struct Id {
  using type = T;
};
template <class T, unsigned N>
int count(typename Id<T>::type (&a)[N], T value) {
  return N + value;
}
int main() {
  int a[2];
  return count(a, 40);
}
