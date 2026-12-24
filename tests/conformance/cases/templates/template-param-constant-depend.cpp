/* cf-test
purpose = "Bind a dependent constant parameter to the earlier type."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <class, auto N> struct Size {
  int n = sizeof(N);
};
template <template <class U, U> class T> int f() {
  return T<long long, 2>{}.n + 34;
}
int main() { return f<Size>(); }
