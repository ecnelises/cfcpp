/* cf-test
purpose = "A qualified call can initialize a cast at the start of an arithmetic expression"
clauses = ["expr.type.conv","expr.cast"]
mode = "run"
result = 42
*/
namespace N {
template <class T> constexpr int f(T n) { return n; }
} // namespace N
constexpr int g(int n) { return (int(N::f<int>(n)) + 2); }
int main() { return g(40); }
