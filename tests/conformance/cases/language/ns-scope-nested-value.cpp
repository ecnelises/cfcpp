/* cf-test
purpose = "Resolve a namespace qualifier introduced by a using-directive."
clauses = ["namespace.udir", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace Root::Child {
inline constexpr int v = 42;
}
using namespace Root;
int main() { return Child::v; }
