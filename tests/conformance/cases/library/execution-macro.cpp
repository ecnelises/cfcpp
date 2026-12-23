/* cf-test
purpose = "Declare unsequenced execution support from the policy and version headers."
clauses = ["execution.syn", "version.syn"]
mode = "run"
result = 42
*/
#include <version>
static_assert(__cpp_lib_execution == 201902L);
#include <execution>
static_assert(__cpp_lib_execution == 201902L);
int main() { return 42; }
