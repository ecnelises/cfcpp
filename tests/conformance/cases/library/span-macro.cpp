/* cf-test
purpose = "The span macro first advertises bounds checked access in C++26."
clauses = ["span.syn","version.syn"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_span == 202311L);
#else
static_assert(__cpp_lib_span == 202002L);
#endif
int main() { return 42; }
