/* cf-test
purpose = "Resolve a base template specialization at instantiation."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T data;
};
template<class T> struct D : B<T> {
  using B<T>::operator=;
  int n;
};
int main() {
  D<int> d{{10}, 20};
  d = B<int>{22};
  return d.data + d.n;
}
