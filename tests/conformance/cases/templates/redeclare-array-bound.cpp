/* cf-test
purpose = "Merge array reference parameters and renamed dependent bounds."
clauses = ["temp.over.link"]
mode = "run"
result = 42
hosted = false
*/
template <class T, int N> T first(T (&)[N]);
template <typename U, int M> U first(U (&a)[M]) { return a[0]; }
int main() {
  int a[2] = {42, 0};
  return first(a);
}
