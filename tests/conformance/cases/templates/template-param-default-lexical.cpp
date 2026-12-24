/* cf-test
purpose = "Resolve a type default before local declarations can hide it."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
using T = int;
template <class U> constexpr int n = sizeof(U);
template <template <class = T> auto V> int f() {
  using T = short;
  return V<> + 38;
}
int main() { return f<n>(); }
