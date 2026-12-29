/* cf-test
purpose = "Select the parent namespace overload when an inline namespace adds another signature."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
namespace N {
inline namespace V {
int f(double) { return 0; }
} // namespace V
int f(int);
} // namespace N
int N::f(int n) { return n; }
int main() { return N::f(42); }
