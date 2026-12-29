/* cf-test
purpose = "Match the parameter list against an inline namespace overload."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
namespace N {
inline namespace V {
int f(int);
}
int f(double) { return 0; }
} // namespace N
int N::f(int n) { return n; }
int main() { return N::f(42); }
