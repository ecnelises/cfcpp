/* cf-test
purpose = "Advertise exclusive creation and native handles only in the corresponding language modes."
clauses = ["version.syn","ios.base"]
mode = "constexpr"
*/
#include <ios>
#if __cplusplus >= 202302L
static_assert(__cpp_lib_ios_noreplace == 202207L);
#elif defined(__cpp_lib_ios_noreplace)
#error unexpected ios noreplace
#endif
#include <fstream>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_fstream_native_handle == 202306L);
#elif defined(__cpp_lib_fstream_native_handle)
#error unexpected native handle
#endif
#include <version>
static_assert(bool(std::ios::out));
