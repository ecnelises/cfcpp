/* cf-test
purpose = "Parentheses can enclose a cast of a qualified function template call"
clauses = ["expr.type.conv","expr.cast"]
mode = "run"
result = 42
*/
namespace N {
template <int N> int f(int x) { return x + N; }
} // namespace N
int main() { return (int(N::f<2>(40))); }
