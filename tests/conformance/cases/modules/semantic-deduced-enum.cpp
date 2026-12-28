/* cf-test
purpose = "Keep a deduced scoped enumeration distinct from the underlying integer in an exported alias."
clauses = ["module.import", "temp.arg.nontype", "temp.type"]
units = ["units/semantic_deduced_enum.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_deduced_enum;
static_assert(std::is_same_v<Named, Tag<Code::v>> && !std::is_same_v<Named, Tag<42>>);
int main() { return 42; }
