/* cf-test
purpose = "Define a subscript operation returning a reference into a class template."
clauses = ["temp.mem.func","over.sub"]
mode = "run"
result = 42
*/
template <class T> struct Array {
  T a[2];
  T &operator[](int);
};
template <class T> T &Array<T>::operator[](int i) { return a[i]; }
int main() {
  Array<int> a{{20, 17}};
  a[1] += 5;
  return a[0] + a[1];
}
