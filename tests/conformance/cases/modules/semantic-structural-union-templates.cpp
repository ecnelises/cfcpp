/* cf-test
purpose = "Round-trip structural aggregate union non-type template parameters and their active variant identity through semantic module interfaces."
clauses = ["module.interface", "temp.arg.nontype", "temp.type"]
mode = "run"
result = 42
units = ["units/structural_union_templates.cppm"]
*/
import structural_union_templates;
#include <type_traits>
static_assert(std::is_same_v<IntTag, UTag<Value{.i = 40}>>);
static_assert(std::is_same_v<IntTag, UTagAlias<Value{.i = 40}>>);
static_assert(!std::is_same_v<ZeroIntTag, ZeroDblTag>);
static_assert(std::is_same_v<ZeroIntTag, UTag<Value{.i = 0}>>);
static_assert(std::is_same_v<ZeroDblTag, UTag<Value{.d = 0.0}>>);
int main() { return read_utags(IntTag{}, ZeroIntTag{}, ZeroDblTag{}); }
