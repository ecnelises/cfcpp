/* cf-test
purpose = "Multiple pointer depths introduce const when joining differently qualified pointers"
clauses = ["meta.trans.other","conv.qual"]
mode = "constexpr"
*/
#include <type_traits>
static_assert(std::is_same_v<std::common_type_t<const int **, int **>,
                             const int *const *>);
static_assert(std::is_same_v<std::common_type_t<const int *, volatile int *>,
                             const volatile int *>);
