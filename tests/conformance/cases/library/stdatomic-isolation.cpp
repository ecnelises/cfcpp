/* cf-test
purpose = "Keep the C atomic type macro out of the C++ interface."
clauses = ["atomics.syn", "version.syn"]
mode = "run"
result = 42
*/
#include <atomic>
#include <version>
#ifdef _Atomic
#error C macro leak
#endif
#if __cplusplus < 202302L
#ifdef __cpp_lib_stdatomic_h
#error wrong version
#endif
#else
static_assert(__cpp_lib_stdatomic_h == 202011L);
#endif
int main() { return 42; }
