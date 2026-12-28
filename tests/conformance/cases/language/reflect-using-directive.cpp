/* cf-test
purpose = "A namespace directive leaves the original class declaration reflectable."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
struct T {
  int x;
};
} // namespace lib
using namespace lib;
static_assert(^^T == ^^lib::T);
int main() { return T{42}.x; }
