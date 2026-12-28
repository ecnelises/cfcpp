/* cf-test
purpose = "Keep external linkage on an enumeration from a linkage specification."
clauses = ["expr.reflect", "meta.reflection.queries", "module.reach", "basic.link"]
years = [26]
units = ["units/semantic_attachment_enum.cppm"]
mode = "run"
result = 42
*/
#include <meta>
import semantic_attachment_enum;
using namespace std::meta;
constexpr auto entity = dealias(^^Alias);
static_assert(has_linkage(entity));
static_assert(!has_module_linkage(entity));
static_assert(has_external_linkage(entity));
static_assert(!has_internal_linkage(entity));
int main() { return 42; }
