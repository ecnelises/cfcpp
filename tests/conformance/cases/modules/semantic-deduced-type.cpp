/* cf-test
purpose = "Preserve the scalar type and value of each imported placeholder argument."
clauses = ["module.import", "temp.arg.nontype", "temp.type"]
units = ["units/semantic_deduced_type.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_deduced_type;
static_assert(std::is_same_v<A, Tag<42>> && std::is_same_v<U, Tag<42u>>);
static_assert(!std::is_same_v<A, U> && !std::is_same_v<A, D>);
static_assert(std::is_same_v<D, Tag<42.0>> && std::is_same_v<B, Tag<true>>);
static_assert(std::is_same_v<Null, Tag<nullptr>>);
int main() { return 42; }
