/* cf-test
purpose = "Expose the C23 bit utility version and target byte order."
clauses = ["stdbit.h.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <stdbit.h>

#include <bit>
#include <version>
static_assert(__cpp_lib_stdbit_h == 202603L);
static_assert(__STDC_VERSION_STDBIT_H__ == 202311L);
static_assert(__STDC_ENDIAN_BIG__ != __STDC_ENDIAN_LITTLE__);
static_assert((__STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_LITTLE__) ==
              (std::endian::native == std::endian::little));
int main() { return 42; }
