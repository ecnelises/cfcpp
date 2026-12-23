/* cf-test
purpose = "Preserve the addressability of a specialization that selects an ordinary overload."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
constexpr int twice(char x) { return 2 * x; }
template <class T> constexpr int f(T t) { return twice(t); }
int main() {
  int (*p)(char) = &f<char>;
  return p(21);
}
