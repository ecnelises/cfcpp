/* cf-test
purpose = "Skip invalid macro directives in excluded groups."
clauses = ["cpp.cond", "cpp.predefined"]
mode = "constexpr"
*/
#if 0
#define __cplusplus 0
#undef defined
#undef __LINE__
#endif
static_assert(__cplusplus >= 202002L);
