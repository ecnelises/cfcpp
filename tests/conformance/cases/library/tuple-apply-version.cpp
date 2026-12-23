/* cf-test
purpose = "The apply feature-test macro changes for the new type traits"
clauses = ["version.syn"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <tuple>
#if __cpp_lib_apply != 202506L
#error invalid apply macro
#endif
int main() { return 42; }
