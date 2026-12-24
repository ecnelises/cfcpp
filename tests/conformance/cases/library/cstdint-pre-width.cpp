/* cf-test
purpose = "Keep the C23 header version and width macros out of earlier editions."
clauses = ["cstdint.syn", "climits.syn", "cinttypes.syn"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <cinttypes>
#include <climits>
#if defined(__STDC_VERSION_STDINT_H__) || defined(INT_WIDTH) ||                \
    defined(WCHAR_WIDTH) || defined(INTPTR_WIDTH)
#error unexpected width
#endif
#if defined(__STDC_VERSION_INTTYPES_H__) || defined(PRIbMAX) ||                \
    defined(SCNbFAST32)
#error unexpected binary formatting
#endif
int main() { return 42; }
