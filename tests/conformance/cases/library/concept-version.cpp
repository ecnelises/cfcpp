/* cf-test
purpose = "Feature testing for concepts reflects the comparison common type revision"
clauses = ["concepts.syn","version.syn"]
mode = "constexpr"
*/
#include <concepts>
#if __cplusplus >= 202302L
static_assert(__cpp_lib_concepts >= 202207L);
#else
static_assert(__cpp_lib_concepts >= 202002L);
#endif
