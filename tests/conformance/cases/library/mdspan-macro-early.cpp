/* cf-test
purpose = "Hide C++23 multidimensional views and C++26 slice features in C++20."
clauses = ["version.syn"]
mode = "run"
result = 42
years = [20]
hosted = true
*/
#include <version>
#if defined(__cpp_lib_mdspan) || defined(__cpp_lib_submdspan) ||               \
    defined(__cpp_lib_aligned_accessor)
#error mdspan features available too early
#endif
int main() { return 42; }
