/* cf-test
purpose = "Obtain one template argument from an earlier bound template."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr int n = 42;
template <template <class> auto V, template <class> auto W = V> int f() {
  return W<int>;
}
int main() { return f<n>(); }
