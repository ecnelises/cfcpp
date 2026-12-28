/* cf-test
purpose = "Use the declared type of an object named through an exported binding."
clauses = ["expr.reflect", "meta.reflection.queries", "module.reach", "basic.link"]
years = [26]
units = ["units/semantic_attachment_object.cppm"]
mode = "run"
result = 42
*/
#include <meta>
import semantic_attachment_object;
using namespace std::meta;
constexpr auto entity = ^^decltype(object);
static_assert(!has_linkage(entity));
static_assert(!has_module_linkage(entity));
static_assert(!has_external_linkage(entity));
static_assert(!has_internal_linkage(entity));
int main() { return 42; }
