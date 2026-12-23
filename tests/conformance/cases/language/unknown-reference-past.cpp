/* cf-test
purpose = "Form the one-past pointer and subtract within the same known bound."
clauses = ["expr.const","expr.add"]
mode = "run"
result = 42
years = [23,26]
*/
constexpr int f(int (&a)[4]) { return (&a[3] + 1) - a; }
void g(int (&a)[4]) { static_assert(f(a) == 4); }
int main() { return 42; }
