/* cf-test
purpose = "Declare unsequenced execution support from the policy and version headers."
clauses = ["execution.syn", "version.syn"]
mode = "run"
result = 42
*/
#include <version>
static_assert(__cpp_lib_execution == 201902L);
#if __cplusplus >= 202603L
static_assert(__cpp_lib_freestanding_execution == 202502L);
#elif defined(__cpp_lib_freestanding_execution)
#error unexpected freestanding execution support
#endif
#include <execution>
static_assert(__cpp_lib_execution == 201902L);
#if __cplusplus >= 202603L
static_assert(__cpp_lib_freestanding_execution == 202502L);
#endif
int main() { return 42; }
