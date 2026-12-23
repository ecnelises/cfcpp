/* cf-test
purpose = "Publish bit manipulation feature macros for the selected language mode."
clauses = ["bit.syn", "version.syn"]
mode = "run"
result = 42
*/
#include <bit>
static_assert(__cpp_lib_bitops == 201907L);
static_assert(__cpp_lib_bit_cast == 201806L);
static_assert(__cpp_lib_endian == 201907L);
static_assert(__cpp_lib_int_pow2 == 202002L);
#if __cplusplus >= 202302L
static_assert(__cpp_lib_byteswap == 202110L);
#elif defined(__cpp_lib_byteswap)
#error unexpected C++23 byte swapping support
#endif
#include <version>
int main() { return 42; }
