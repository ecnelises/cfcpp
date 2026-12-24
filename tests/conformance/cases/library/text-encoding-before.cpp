/* cf-test
purpose = "Omit the encoding feature-test macro before C++26."
clauses = ["version.syn"]
mode = "run"
result = 42
years = [20, 23]
*/
#include <version>
#ifdef __cpp_lib_text_encoding
#error premature text encoding support
#endif
int main() { return 42; }
