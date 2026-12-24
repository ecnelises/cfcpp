/* cf-test
purpose = "Expose the C23 width macros for the exact, least and fast types."
clauses = ["cstdint.syn", "climits.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <limits.h>
#include <stdint.h>
#include <wctype.h>
static_assert(__STDC_VERSION_STDINT_H__ == 202311L);
static_assert(INT8_WIDTH == 8 && UINT16_WIDTH == 16 && INT32_WIDTH == 32 &&
              UINT64_WIDTH == 64);
static_assert(INT_FAST16_WIDTH == sizeof(int_fast16_t) * CHAR_BIT);
static_assert(UINT_FAST32_WIDTH == sizeof(uint_fast32_t) * CHAR_BIT);
static_assert(INT_LEAST16_WIDTH == 16 && UINT_LEAST32_WIDTH == 32);
static_assert(WCHAR_WIDTH == sizeof(wchar_t) * 8 &&
              WINT_WIDTH == sizeof(wint_t) * 8);
static_assert(INTPTR_WIDTH == UINTPTR_WIDTH &&
              UINTPTR_WIDTH == sizeof(void *) * 8);
static_assert(PTRDIFF_WIDTH == SIZE_WIDTH && SIZE_WIDTH == 64 &&
              SIG_ATOMIC_WIDTH == 32);
static_assert(BOOL_WIDTH == 1 && CHAR_WIDTH == 8 && SHRT_WIDTH == 16 &&
              INT_WIDTH == 32);
static_assert(LONG_WIDTH == sizeof(long) * 8 && ULLONG_WIDTH == 64);
int main() { return 42; }
