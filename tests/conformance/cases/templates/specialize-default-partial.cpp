/* cf-test
purpose = "The default type in a partial specialization depends on the preceding actual type."
clauses = ["temp.param", "temp.type"]
mode = "run"
result = 42
*/
template <class T, class U = T> struct Kind {
  int n = 0;
};
template <class T> struct Kind<T *> {
  int n = 42;
};
int main() {
  if (Kind<int *, int>{}.n || Kind<int *, long *>{}.n)
    return 1;
  return Kind<int *, int *>{}.n;
}
