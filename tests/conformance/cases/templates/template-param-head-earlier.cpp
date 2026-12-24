/* cf-test
purpose = "Allow a nested default to refer to an earlier parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T, class U> constexpr int n = sizeof(U);
template <template <class T, class U = T> auto V> int f() {
  return V<short> + 40;
}
int main() { return f<n>(); }
