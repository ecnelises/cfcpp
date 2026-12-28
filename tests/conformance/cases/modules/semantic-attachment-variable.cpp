/* cf-test
purpose = "A variable template-id can use an exported binding after import."
clauses = ["expr.reflect", "meta.reflection.queries", "module.reach", "basic.link"]
years = [26]
units = ["units/semantic_attachment_variable.cppm"]
mode = "run"
result = 42
*/
#include <meta>
import semantic_attachment_variable;
using namespace std::meta;
constexpr auto entity = ^^value<int>;
static_assert(has_linkage(entity));
static_assert(!has_module_linkage(entity));
static_assert(has_external_linkage(entity));
static_assert(!has_internal_linkage(entity));
int main() { return 42; }
