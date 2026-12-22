/* cf-test
purpose = "The version header advertises the feature dates applicable to each edition."
clauses = ["version.syn","intseq.intseq"]
mode = "constexpr"
*/
#include <version>
static_assert(__cpp_lib_remove_cvref >= 201711L);
static_assert(__cpp_lib_apply >= 201603L);
static_assert(__cpp_lib_exchange_function >= 201304L);
#if __cplusplus >= 202603L
static_assert(__cpp_lib_integer_sequence >= 202511L);
#else
static_assert(__cpp_lib_integer_sequence >= 201304L);
#endif
#if __cplusplus >= 202302L
static_assert(__cpp_lib_to_underlying >= 202102L);
#endif
