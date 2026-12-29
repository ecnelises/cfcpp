/* cf-test
purpose = "Restore global lookup for an unqualified second initializer."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
constexpr int n = 2;
namespace N {
extern int x;
constexpr int n = 40;
} // namespace N
int N::x = n, y = n;
int main() { return N::x + y; }
