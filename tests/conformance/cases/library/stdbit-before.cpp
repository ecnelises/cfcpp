/* cf-test
purpose = "Keep C23 bit header feature markers out of earlier modes."
clauses = ["version.syn", "bit.syn"]
mode = "run"
result = 42
years = [20, 23]
*/
#include <bit>
#include <version>
#if defined(__cpp_lib_stdbit_h) || defined(__STDC_VERSION_STDBIT_H__)
#error unexpected bit feature
#endif
int main() { return 42; }
