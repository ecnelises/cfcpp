/* cf-test
purpose = "Do not escalate a function template specialization for an already constant call."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
template <class T> constexpr int f(T t) { return twice(20) + t; }
int main() {
  int (*p)(int) = &f<int>;
  return p(2);
}
