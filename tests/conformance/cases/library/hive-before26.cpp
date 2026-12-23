/* cf-test
purpose = "Withhold the hive feature until C++26."
clauses = ["version.syn"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <version>
#ifdef __cpp_lib_hive
#error unexpected hive support
#endif
int main() { return 42; }
