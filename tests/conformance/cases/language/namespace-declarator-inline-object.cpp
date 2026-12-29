/* cf-test
purpose = "Define an inline namespace variable through its parent namespace."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
namespace N {
inline namespace V {
extern int x;
constexpr int v = 42;
} // namespace V
} // namespace N
int N::x = v;
int main() { return N::x; }
