/* cf-test
purpose = "Expose the feature test macros for coroutine support."
clauses = ["coroutine.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
#include <version>
static_assert(__cpp_impl_coroutine >= 201902L &&
              __cpp_lib_coroutine >= 201902L);
int main() { return 42; }
