/* cf-test
purpose = "Defer a default argument until it is used."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
int x = 1;
template <class T> constexpr int f(T t = twice(x)) { return t; }
int main() { return f(42); }
