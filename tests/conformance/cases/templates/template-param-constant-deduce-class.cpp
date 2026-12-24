/* cf-test
purpose = "Bind an integer through a constant parameter before placeholder deduction."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <auto N> struct Size {
  int n = sizeof(N);
};
template <template <long long> class T> int f() { return T<2>{}.n + 34; }
int main() { return f<Size>(); }
