/* cf-test
purpose = "Array lvalues with equal bounds retain the bound and union of qualifiers"
clauses = ["meta.trans.other","conv.array"]
mode = "constexpr"
*/
#include <type_traits>
static_assert(
    std::is_same_v<std::common_reference_t<int (&)[3], const int (&)[3]>,
                   const int (&)[3]>);
