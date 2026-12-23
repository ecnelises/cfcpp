/* cf-test
purpose = "Expose the linear algebra feature in version from C++26."
clauses = ["version.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <version>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_linalg == 202511L);
#elif defined(__cpp_lib_linalg)
#error unexpected linear algebra feature
#endif
int main() { return 42; }
