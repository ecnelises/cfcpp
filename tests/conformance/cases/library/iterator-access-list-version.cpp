/* cf-test
purpose = "The C++26 initializer_list revision is visible through version and the component header"
clauses = ["version.syn","initializer.list.syn"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <iterator>
#include <version>
static_assert(__cpp_lib_initializer_list == 202511L);
int main() { return 42; }
