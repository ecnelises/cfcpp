/* cf-test
purpose = "Import a structural class parameter object with its deduced type and field values."
clauses = ["module.import", "temp.arg.nontype", "temp.type"]
units = ["units/semantic_deduced_object.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_deduced_object;
static_assert(std::is_same_v<Object, Tag<Pair{40, 2}>>);
static_assert(!std::is_same_v<Object, Tag<Pair{2, 40}>>);
int main() { return 42; }
