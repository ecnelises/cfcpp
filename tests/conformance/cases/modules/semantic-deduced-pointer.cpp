/* cf-test
purpose = "Distinguish the address of an exported variable, a typed null pointer and nullptr."
clauses = ["module.import", "temp.arg.nontype", "temp.type"]
units = ["units/semantic_deduced_pointer.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_deduced_pointer;
static_assert(std::is_same_v<Ptr, Tag<&item>>);
static_assert(std::is_same_v<Nil, Tag<static_cast<int *>(nullptr)>>);
static_assert(!std::is_same_v<Nil, Tag<nullptr>>);
int main() { return 42; }
