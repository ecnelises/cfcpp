/* cf-test
purpose = "The byte feature-test macro is supplied by cstddef."
clauses = ["cstddef.syn","version.syn"]
mode = "run"
result = 42
hosted = false
*/
#include <cstddef>
static_assert(__cpp_lib_byte == 201603L);
int main() { return 42; }
