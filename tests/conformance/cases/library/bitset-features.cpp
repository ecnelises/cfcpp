/* cf-test
purpose = "Publish the per-edition bitset feature test macros."
clauses = ["bitset.syn","version.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
#include <version>
#if __cplusplus >= 202302L && __cpp_lib_constexpr_bitset < 202207L
#error missing constexpr bitset
#endif
#if __cplusplus >= 202603L && __cpp_lib_bitset < 202306L
#error missing string view constructor
#endif
int main() { return 42; }
