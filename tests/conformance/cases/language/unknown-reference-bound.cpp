/* cf-test
purpose = "Recover a known array bound through an unknown parameter reference."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
template <class T, unsigned long N> constexpr int count(T (&)[N]) { return N; }
int get(const int (&a)[2]) {
  constexpr auto n = count(a);
  return n + 40;
}
int main() {
  int a[] = {1, 2};
  return get(a);
}
