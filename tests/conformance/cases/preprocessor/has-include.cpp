/* cf-test
purpose = "The standard cstddef header is available to a hosted program."
clauses = ["cpp.cond","cpp.include"]
mode = "accept"
*/
#if !__has_include(<cstddef>)
#error cstddef must be available
#endif
#include <cstddef>
std::size_t f() { return sizeof(10); }
