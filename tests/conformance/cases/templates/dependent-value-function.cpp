/* cf-test
purpose = "Explicit arguments override an invalid integer default and function deduction supplies a different parameter when available."
clauses = ["temp.arg.nontype", "temp.param", "temp.deduct"]
mode = "run"
result = 42
*/
template<int N, int A = 42 / N> constexpr int answer() { return A; }
static_assert(answer<0, 42>() == 42);
int main() { return answer<1>(); }
