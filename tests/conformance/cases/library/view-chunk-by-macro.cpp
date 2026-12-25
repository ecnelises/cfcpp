/* cf-test
purpose = "Advertise the C++23 chunk-by feature in the version header."
clauses = ["ranges.syn"]
mode = "constexpr"
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
[cxx20]
reference_requires = {}
*/
#include <version>
#if __cplusplus >= 202302L
static_assert(__cpp_lib_ranges_chunk_by >= 202202L);
#elif defined(__cpp_lib_ranges_chunk_by)
#error unexpected chunk_by
#endif
