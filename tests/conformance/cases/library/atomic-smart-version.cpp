/* cf-test
purpose = "Check smart pointer feature levels in each language mode."
clauses = ["util.smartptr.atomic.shared", "version.syn"]
mode = "run"
result = 42
*/
#include <version>
static_assert(__cpp_lib_atomic_shared_ptr == 201711L);
static_assert(__cpp_lib_atomic_value_initialization == 201911L);
#if __cplusplus >= 202603L
static_assert(__cpp_lib_constexpr_memory == 202506L);
#elif __cplusplus >= 202302L
static_assert(__cpp_lib_constexpr_memory == 202202L);
#else
static_assert(__cpp_lib_constexpr_memory == 201811L);
#endif
int main() { return 42; }
