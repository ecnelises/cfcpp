/* cf-test
purpose = "Reflect the original scoped enumerator alongside a using enum declaration."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
enum class E { v = 42 };
using enum E;
static_assert(is_enumerator(^^E::v));
int main() { return int(v); }
