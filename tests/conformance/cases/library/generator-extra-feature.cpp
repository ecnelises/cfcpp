/* cf-test
purpose = "Verify both the library and core language coroutine feature macros."
clauses = ["generator.syn","version.syn"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
#include <version>
static_assert(__cpp_lib_generator == 202207L);
static_assert(__cpp_impl_coroutine == 201902L);
int main() { return 42; }
