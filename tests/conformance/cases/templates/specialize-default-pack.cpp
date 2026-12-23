/* cf-test
purpose = "Matching omitted parameters cannot silently discard an argument pack."
clauses = ["temp.param", "temp.variadic"]
mode = "run"
result = 42
*/
template <class T, class U = long, class... Rest> struct Holder {
  int n = 0;
};
template <class T> struct Holder<T *> {
  int n = 42;
};
int main() {
  if (Holder<char *, long, short>{}.n || Holder<int *, char>{}.n)
    return 1;
  return Holder<int *>{}.n;
}
