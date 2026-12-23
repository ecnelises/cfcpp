/* cf-test
purpose = "Expose both C and C++ feature macros in the checked arithmetic header."
clauses = ["version.syn","stdckdint.h.syn"]
mode = "constexpr"
years = [26]
*/
#include <stdckdint.h>
static_assert(__cpp_lib_stdckdint_h == 202603L);
static_assert(__STDC_VERSION_STDCKDINT_H__ == 202311L);
int x;
static_assert(sizeof(ckd_mul(&x, 1, 2)) == sizeof(bool));
