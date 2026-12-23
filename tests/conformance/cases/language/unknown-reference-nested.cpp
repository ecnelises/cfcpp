/* cf-test
purpose = "Project an inner array at a known index to recover its bound."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
template <int N> constexpr int size(const int (&)[N]) { return N; }
void g(int (&x)[2][3]) { static_assert(size(x[1]) == 3); }
int main() { return 42; }
