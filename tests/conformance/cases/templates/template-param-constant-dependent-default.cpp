/* cf-test
purpose = "Bind a converted constant once before using it in a default."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <auto, auto N> constexpr int n = N;
template <template <long long V, int M = sizeof(V)> auto T> int f() {
  return T<1> + 34;
}
int main() { return f<n>(); }
