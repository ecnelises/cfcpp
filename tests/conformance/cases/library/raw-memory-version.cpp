/* cf-test
purpose = "Select the constexpr raw memory feature level by language edition."
clauses = ["memory.syn", "version.syn"]
mode = "run"
result = 42
*/
#include <memory>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_raw_memory_algorithms == 202411L);
#else
static_assert(__cpp_lib_raw_memory_algorithms == 201606L);
#endif
#include <version>
int main() { return 42; }
