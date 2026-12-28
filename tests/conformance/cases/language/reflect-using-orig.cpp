/* cf-test
purpose = "Find the original qualified class beside its using-declaration."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
struct Item {
  int x;
};
} // namespace lib
using lib::Item;
static_assert(is_type(^^lib::Item));
int main() { return Item{42}.x; }
