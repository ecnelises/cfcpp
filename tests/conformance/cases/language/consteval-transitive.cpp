/* cf-test
purpose = "Propagate immediate requirements to a calling template specialization."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
template <class T> constexpr int f(T t) { return twice(t); }
template <class T> constexpr int g(T t) { return f(t) + 2; }
int main() { return g(20); }
