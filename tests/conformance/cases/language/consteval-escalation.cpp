/* cf-test
purpose = "Escalate the instantiated constexpr function when the argument is a parameter."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
template <class T> constexpr int f(T t) { return twice(t); }
int main() { return f(21); }
