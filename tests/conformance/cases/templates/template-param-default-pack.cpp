/* cf-test
purpose = "Evaluate a default in a pack of template parameters."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T> constexpr int n = sizeof(T);
template <template <class = char> auto... V> int f() {
  return (V<> + ...) + 40;
}
int main() { return f<n, n>(); }
