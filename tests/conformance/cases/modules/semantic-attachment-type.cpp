/* cf-test
purpose = "A distinct type alias can reference an exported using-declaration."
clauses = ["expr.reflect", "meta.reflection.queries", "module.reach", "basic.link"]
years = [26]
units = ["units/semantic_attachment_type.cppm"]
mode = "run"
result = 42
*/
#include <meta>
import semantic_attachment_type;
using namespace std::meta;
constexpr auto entity = dealias(^^Alias);
static_assert(has_linkage(entity));
static_assert(!has_module_linkage(entity));
static_assert(has_external_linkage(entity));
static_assert(!has_internal_linkage(entity));
int main() { return 42; }
