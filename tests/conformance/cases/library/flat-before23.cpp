/* cf-test
purpose = "Keep flat adaptor feature macros out of C++20."
clauses = ["version.syn"]
mode = "run"
result = 42
years = [20]
hosted = true
*/
#include <version>
#if defined(__cpp_lib_flat_map) || defined(__cpp_lib_flat_set)
#error unexpected flat adaptor feature
#endif
int main() { return 42; }
