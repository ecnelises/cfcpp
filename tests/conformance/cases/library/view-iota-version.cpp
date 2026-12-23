/* cf-test
purpose = "Expose the indices feature macro only in C++26"
clauses = ["range.iota.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
#include <version>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_ranges_indices == 202506L);
#else
#ifdef __cpp_lib_ranges_indices
#error indices is not available in this edition
#endif
#endif
int main() { return 42; }
