/* cf-test
purpose = "Advertise the C++26 virtual base relationship through the version header."
clauses = ["version.syn","meta.rel"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <version>
static_assert(__cpp_lib_is_virtual_base_of == 202406L);
int main() { return 42; }
